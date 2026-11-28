// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef NETWORK_H
#define NETWORK_H

#include "Export.h"
#include "Log.h"
#include "NetworkSession.h"
#include "ecs/Entity.h"
#include "util/FunctionSubscribe.h"
#include <tuple>
#include <utility>

// An RPC that calls a method of this script, removed with the script
#define REGISTER_RPC(NAME, METHOD) \
    ::doriax::Network::registerRpc(NAME, this, &std::remove_pointer_t<decltype(this)>::METHOD, DORIAX_EVENT_SUBSCRIPTION_TAG(METHOD))

// A member of this script that the clients take from the server
#define REGISTER_SYNC(MEMBER) \
    ::doriax::Network::sync(this->getScene(), this->getEntity(), #MEMBER, &this->MEMBER, nullptr, DORIAX_EVENT_SUBSCRIPTION_TAG(MEMBER))

namespace doriax {

    class Scene;

    // Multiplayer by RPCs: a server, which is peer 1, and clients that only reach it
    /// A multiplayer session: one server and its clients, on UDP for desktop and mobile builds and on
    /// WebSocket for web builds. Peers call functions on each other with RPCs. A client only reaches
    /// the server. See Multiplayer for the model and how to use it.
    /// https://docs.doriax.org/reference/classes/network/
    class DORIAX_API Network {

        friend class Engine;
        friend class NetworkSystem;

    private:
        static NetworkSession& getSession();

        // Called by Engine
        static void update();
        static void flush();
        static void clearSubscriptions();
        static void removeSubscriptionsByTag(const std::string& substring);
        static void reset();

        template<typename... Args>
        static void registerTyped(const std::string& name, std::function<void(int, Args...)> function, const std::string& tag){
            registerRawRpc(name, [name, function](int sender, Packet& packet){
                std::tuple<std::decay_t<Args>...> values;
                if (readValues(packet, values, std::index_sequence_for<Args...>{})){
                    std::apply([&](auto&... value){ function(sender, value...); }, values);
                }else{
                    Log::error("Network: wrong arguments in RPC %s from peer %i", name.c_str(), sender);
                }
            }, tag);
        }

        template<typename Tuple, size_t... I>
        static bool readValues(Packet& packet, Tuple& values, std::index_sequence<I...>){
            return (packet.readValue(std::get<I>(values)) && ...) && packet.getRemaining() == 0;
        }

    public:
        static constexpr int ALL = NetworkSession::ALL;
        static constexpr int SERVER = NetworkSession::SERVER;

        // UDP, and WebSocket (TCP) for web builds, on the same port
        /// Starts a server on the port: UDP, and TCP for the WebSocket connections of web builds. False
        /// when a port can't be opened, or in a web build, which can't host. Any session this peer was in
        /// is closed first.
        static bool host(uint16_t port, int maxPeers = 32);
        // a server without sockets, for a single player
        /// A server that opens no port and accepts no client, so a single player runs the same code as a
        /// multiplayer session. RPCs sent to `SERVER` are called here.
        static bool hostOffline();
        // UDP, or WebSocket in web builds and for ws:// addresses
        /// Connects to a server by host name or IP address. False when the attempt can't start, as with a
        /// name that does not resolve. Otherwise `onConnected` or `onConnectionFailed` reports the result.
        static bool connect(const std::string& address, uint16_t port = 0);
        /// Leaves the session: a server disconnects its clients, a client leaves its server. No event fires
        /// on this peer.
        static void close();
        // server only
        /// On the server, removes a client. `onPeerDisconnected` fires for it.
        static void disconnect(int peer);

        /// Whether this peer is offline, connecting, connected to a server or hosting. `state` in Lua.
        static NetworkState getState();
        // hosting, also offline
        /// `isServer()` is true while hosting, also offline. `isConnected()` is true on a client once the
        /// server accepted it.
        static bool isServer();
        static bool isConnected();
        // this peer: 1 on the server, 0 while not connected
        /// The number of this peer: 1 on the server, 2 or more on a client, 0 while not connected. `id` in
        /// Lua.
        static int getId();
        /// The connected peers: the clients on the server, and only the server on a client.
        static std::vector<int> getPeers();
        // round trip in milliseconds, 0 while unknown
        /// The round trip to a peer in milliseconds, measured every second. 0 while unknown.
        static float getPing(int peer = SERVER);

        // peers with different versions refuse each other
        /// A server refuses clients whose version differs from its own, with the reason `version`. Set it
        /// before hosting or connecting. See Versions.
        static void setVersion(const std::string& version);
        // for tests: delay in milliseconds on what is sent, loss from 0 to 1
        /// Simulates a bad connection on what this peer sends: `latency` and `jitter` in milliseconds, and
        /// `loss` from 0 to 1 for the share of unreliable RPCs dropped. Zeros turn it off. See Testing.
        static void setSimulation(float latency, float jitter, float loss);

        // function(int sender, values...), called by the peers
        template<typename Function>
        /// Registers the function a peer calls with this name. It receives the sender's number and then the
        /// values. A name holds one function: registering it again replaces the earlier one.
        static void registerRpc(const std::string& name, Function function){
            registerTyped(name, std::function(function), "");
        }
        // a method of a script, see REGISTER_RPC
        template<class T, typename... Args>
        /// Registers the function a peer calls with this name. It receives the sender's number and then the
        /// values. A name holds one function: registering it again replaces the earlier one.
        static void registerRpc(const std::string& name, T* instance, void (T::*method)(int, Args...), const std::string& tag){
            registerTyped(name, std::function<void(int, Args...)>([instance, method](int sender, Args... args){
                (instance->*method)(sender, args...);
            }), tag);
        }
        /// Removes a function. RPCs that arrive for an unknown name are logged and ignored.
        static void unregisterRpc(const std::string& name);

        // to a peer, to ALL, or to this peer to call it here
        template<typename... Args>
        /// Calls the function registered as `name` on the target: a peer, `ALL`, or this peer's own number
        /// to call it here on the next frame. False when the target is not connected or there is no
        /// session.
        static bool rpc(int target, const std::string& name, const Args&... args){
            Packet values;
            (values.writeValue(args), ...);

            return sendRpc(target, name, values, NetworkDelivery::RELIABLE);
        }
        // may be lost, for values sent again every tick
        template<typename... Args>
        static bool rpcUnreliable(int target, const std::string& name, const Args&... args){
            Packet values;
            (values.writeValue(args), ...);

            return sendRpc(target, name, values, NetworkDelivery::UNRELIABLE);
        }

        // on the server, creates the bundle here and on the clients
        /// On the server, creates an instance of a bundle in the scene and in the same scene of every
        /// client. The root of the bundle needs a NetworkComponent. Returns the root, or no entity when
        /// this peer is not the server. Destroying the instance destroys it on the clients too. See
        /// Entities that follow the server.
        static Entity spawn(const std::string& bundle, Scene* scene, int owner = SERVER);
        // the peer in the entity's NetworkComponent, 0 without one
        /// The peer an entity was spawned for: 1, the server, for an entity of the scene, and 0 for an
        /// entity without a NetworkComponent. `isOwner` is true when it is this peer.
        static int getOwner(Scene* scene, Entity entity);
        static bool isOwner(Scene* scene, Entity entity);

        // A value the clients take from the server, with a call when it changes there
        template<typename T>
        static void sync(Scene* scene, Entity entity, const std::string& name, T* value, std::function<void()> changed = nullptr, const std::string& tag = ""){
            syncRaw(scene, entity, name, [value](Packet& packet){
                packet.writeValue(*value);
            }, [value, changed](Packet& packet){
                T received;
                if (packet.readValue(received) && !(received == *value)){
                    *value = received;
                    if (changed){
                        changed();
                    }
                }
            }, tag);
        }

        // For the script bindings, which read and write the values of a packet themselves
        static void registerRawRpc(const std::string& name, NetworkSession::RpcHandler handler, const std::string& tag = "");
        static bool sendRpc(int target, const std::string& name, const Packet& values, NetworkDelivery delivery);
        static void syncRaw(Scene* scene, Entity entity, const std::string& name, std::function<void(Packet&)> read, std::function<void(Packet&)> write, const std::string& tag = "");

        // on the server
        static FunctionSubscribe<void(int)> onPeerConnected;
        static FunctionSubscribe<void(int)> onPeerDisconnected;
        // on a client
        static FunctionSubscribe<void()> onConnected;
        // unreachable, timeout, version, full or protocol
        static FunctionSubscribe<void(std::string)> onConnectionFailed;
        static FunctionSubscribe<void()> onDisconnected;
    };

}

#endif //NETWORK_H
