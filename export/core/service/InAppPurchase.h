// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef INAPPPURCHASE_H
#define INAPPPURCHASE_H

#include "Export.h"
#include "util/FunctionSubscribe.h"
#include <functional>
#include <map>
#include <mutex>
#include <string>
#include <vector>

namespace doriax {

    // Sent to the platform as integers, so keep the order
    enum class ProductType{
        INAPP, // one-time product: consumable or not. Also an iOS non-renewing subscription, which the store never expires: check purchaseTime.
        SUBS
    };

    enum class PurchaseState{
        UNSPECIFIED,
        PURCHASED,
        PENDING // waiting for payment: do not grant yet
    };

    // Google Play Billing response codes, which iOS maps StoreKit errors to
    enum class BillingResponse{
        SERVICE_TIMEOUT = -3,
        FEATURE_NOT_SUPPORTED = -2,
        SERVICE_DISCONNECTED = -1,
        OK = 0,
        USER_CANCELED = 1,
        SERVICE_UNAVAILABLE = 2,
        BILLING_UNAVAILABLE = 3,
        ITEM_UNAVAILABLE = 4,
        DEVELOPER_ERROR = 5,
        FATAL_ERROR = 6, // ERROR in Google Play Billing
        ITEM_ALREADY_OWNED = 7,
        ITEM_NOT_OWNED = 8,
        NETWORK_ERROR = 12
    };

    enum class RecurrenceMode{
        INFINITE_RECURRING,
        FINITE_RECURRING,
        NON_RECURRING
    };

    // How a subscription change bills the remaining time of the old plan
    enum class SubscriptionReplacementMode{
        WITH_TIME_PRORATION,
        CHARGE_PRORATED_PRICE,
        WITHOUT_PRORATION,
        CHARGE_FULL_PRICE,
        DEFERRED,
        KEEP_EXISTING
    };

    struct PricingPhase{
        std::string price; // formatted with the currency symbol
        long long priceMicros = 0;
        std::string currencyCode;
        std::string billingPeriod; // ISO 8601 (P1M), empty for one-time products
        int billingCycleCount = 0;
        RecurrenceMode recurrenceMode = RecurrenceMode::NON_RECURRING;
    };

    // A subscription base plan or offer, or a purchase option of a one-time product
    struct ProductOffer{
        std::string offerToken;
        std::string offerId; // empty for a base plan
        std::string basePlanId; // purchase option id for one-time products
        std::vector<std::string> tags;
        std::vector<PricingPhase> pricingPhases;
    };

    struct ProductDetails{
        std::string productId;
        ProductType type = ProductType::INAPP;
        std::string title;
        std::string name;
        std::string description;
        // For a subscription, the recurring price of the plan bought without an offer token
        std::string price;
        long long priceMicros = 0;
        std::string currencyCode;
        std::vector<ProductOffer> offers;
    };

    struct PurchaseDetails{
        std::string orderId; // on iOS, the transaction id
        std::string productId;
        std::vector<std::string> productIds;
        ProductType productType = ProductType::INAPP;
        std::string purchaseToken; // on iOS, the original transaction id
        long long purchaseTime = 0; // milliseconds since the epoch
        PurchaseState state = PurchaseState::UNSPECIFIED;
        int quantity = 1;
        bool acknowledged = false;
        bool autoRenewing = false;
        bool suspended = false; // subscription on hold for a payment problem: do not grant
        bool restored = false; // reported by queryPurchases, not by a purchase flow
        std::string packageName;
        std::string obfuscatedAccountId;
        std::string obfuscatedProfileId;
        // Signed purchase data, to verify on a server. On iOS, the transaction JSON and its JWS.
        std::string originalJson;
        std::string signature;
    };

    // What InAppPurchase gives the platform to launch a purchase
    struct PurchaseParams{
        std::string productId;
        std::string offerToken;
        std::string oldPurchaseToken;
        std::string oldProductId;
        SubscriptionReplacementMode replacementMode = SubscriptionReplacementMode::WITH_TIME_PRORATION;
        std::string obfuscatedAccountId;
        std::string obfuscatedProfileId;
    };

    // What a platform with an app store implements, see System::getInAppPurchaseBackend.
    // Called from the engine thread, it answers through the InAppPurchase::system* callbacks.
    class DORIAX_API InAppPurchaseBackend {
    public:
        virtual ~InAppPurchaseBackend() = default;

        virtual void initialize() = 0;
        virtual bool isReady() = 0;
        virtual void queryProducts(const std::vector<std::string>& productIds, ProductType type) = 0;
        virtual void purchase(const PurchaseParams& params) = 0;
        virtual void acknowledgePurchase(const std::string& purchaseToken) = 0;
        virtual void consumePurchase(const std::string& purchaseToken) = 0;
        virtual void queryPurchases(ProductType type) = 0;
        virtual void restorePurchases() = 0;
        virtual void openSubscriptionManagement(const std::string& productId) = 0;
        virtual void showInAppMessages() = 0;
    };

    // Google Play Billing on Android and StoreKit 2 on iOS. Results arrive as events at the start of a frame.
    // Acknowledge or consume a purchase within three days, or Google Play refunds it.
    /// One-time products, consumable or not, and subscriptions, through Google Play Billing on Android
    /// and StoreKit 2 on iOS. Exports include it only when Google Play Billing is enabled in the
    /// project's Android settings, or App Store Purchases in its iOS settings. On every other platform
    /// the calls report `BILLING_UNAVAILABLE` through their events.
    /// https://docs.doriax.org/reference/classes/inapppurchase/
    class DORIAX_API InAppPurchase {

        friend class Engine;

    private:
        static std::map<std::string, ProductDetails> products;
        static std::vector<PurchaseDetails> purchases;
        static std::string obfuscatedAccountId;
        static std::string obfuscatedProfileId;

        static std::mutex eventMutex;
        static std::vector<std::function<void()>> pendingEvents;

        static void postEvent(std::function<void()> event);
        static void launchPurchase(const PurchaseParams& params);
        static void storePurchase(const PurchaseDetails& purchase);

        // Called by Engine
        static void dispatchEvents();
        static void clearSubscriptions();
        static void removeSubscriptionsByTag(const std::string& substring);
        static void reset();

    public:
        // Calls before onInitialized reports OK fail with SERVICE_DISCONNECTED
        /// Connects to the store. `onInitialized(response, message)` reports `OK` once it is ready, and
        /// every call before that fails with `SERVICE_DISCONNECTED`. Calling `initialize()` again while
        /// connected reports `OK` again.
        static void initialize();
        static bool isReady();

        // Results go to getProducts and getProduct
        /// Fetches the details of these products, which must all be of `type`: their localized names,
        /// descriptions, prices and, for subscriptions, plans and offers. `onProductsQueried(response,
        /// message)` reports when they are stored, and products the store does not know are left out. On
        /// iOS so are products of the other type, and the message names both kinds. An empty list reports
        /// `DEVELOPER_ERROR`. In Lua, pass a table of strings.
        static void queryProducts(const std::vector<std::string>& productIds, ProductType type);
        /// The products queried so far. `getProduct()` returns an empty `ProductDetails` for a product that
        /// was not queried, so check `hasProduct()` first.
        static bool hasProduct(const std::string& productId);
        /// The products queried so far. `getProduct()` returns an empty `ProductDetails` for a product that
        /// was not queried, so check `hasProduct()` first.
        static ProductDetails getProduct(const std::string& productId);
        static std::vector<ProductDetails> getProducts();

        // Needs the product queried first. An empty offerToken buys the first base plan.
        // iOS ignores offerToken: a product has one plan, with its introductory offer.
        /// Opens the store's purchase screen for a queried product. The result is `onPurchaseUpdated` for a
        /// completed or pending purchase, or `onPurchaseFailed(productId, response, message)`, for example
        /// with `USER_CANCELED`, `ITEM_ALREADY_OWNED`, or `ITEM_UNAVAILABLE` for a product that was not
        /// queried.
        static void purchase(const std::string& productId, const std::string& offerToken = "");
        // KEEP_EXISTING carries the old plan's payments over and ignores offerToken.
        // iOS just buys the product, and the App Store replaces the one in its group.
        /// Replaces an owned subscription with another plan or product, an upgrade or a downgrade.
        /// `oldPurchaseToken` must belong to a purchase in `getPurchases()`, so query `SUBS` purchases
        /// first; otherwise `onPurchaseFailed` reports `DEVELOPER_ERROR`. `mode` decides how the time left
        /// on the old plan is billed. `KEEP_EXISTING` keeps the old plan's payment schedule and ignores
        /// `offerToken`.
        static void changeSubscription(const std::string& productId, const std::string& offerToken, const std::string& oldPurchaseToken, SubscriptionReplacementMode mode = SubscriptionReplacementMode::WITH_TIME_PRORATION);

        // On iOS, acknowledging or consuming finishes the purchase's transactions
        /// Settle a `PURCHASED` purchase. Google Play refunds one left unsettled for three days, and the
        /// App Store delivers it again at every launch. On iOS, settling finishes the purchase's
        /// transactions.
        static void acknowledgePurchase(const std::string& purchaseToken);
        // Consuming also acknowledges, and lets the product be bought again. Grant and save it first,
        // once per purchaseToken: a purchase can be reported twice, and never again once consumed.
        static void consumePurchase(const std::string& purchaseToken);

        // Reports owned purchases with onPurchaseUpdated, then onPurchasesQueried.
        // Call it at startup and on resume.
        /// Asks the store for the player's purchases of `type`: active subscriptions, products bought once,
        /// and consumables not consumed yet. Each one is reported through `onPurchaseUpdated` with
        /// `restored` set, then `onPurchasesQueried(type, response, message)` fires. With `OK`, the result
        /// replaces the stored purchases of that type, so refunded and expired ones go away.
        static void queryPurchases(ProductType type);
        // For a Restore Purchases button: queries both types, after an account sync on iOS
        /// For a Restore Purchases button: queries the purchases of both types, as two `queryPurchases`
        /// calls do. On iOS it first syncs the player's App Store account, which may ask them to sign in; a
        /// failed sync reports its error through both `onPurchasesQueried` events. Apple's review
        /// guidelines ask apps to offer a way to restore purchases that can be restored.
        static void restorePurchases();
        /// The purchases known in this session, from purchase screens and `queryPurchases`, less the
        /// consumed ones. `isPurchased()` is true when one of them includes the product, is `PURCHASED`,
        /// and is not `suspended`. It does not check acknowledgment.
        static std::vector<PurchaseDetails> getPurchases();
        static bool isPurchased(const std::string& productId);

        // Hashed user ids that Google Play uses against fraud. iOS sends a UUID account id as appAccountToken.
        /// A hashed id of the player's account in your game, and of a profile within it, attached to the
        /// next purchases. Google Play uses them against fraud, and they come back in `PurchaseDetails` for
        /// your server. Never pass plain personal data.
        static void setObfuscatedAccountId(const std::string& accountId);
        static void setObfuscatedProfileId(const std::string& profileId);

        // The store's subscription management, for one subscription or all of them.
        // iOS shows it over the game and queries the subscriptions again when it closes.
        /// Opens the store's subscription management, on one subscription or on all of them, where the
        /// player can cancel or fix a payment. On Android it opens Google Play's subscription center. On
        /// iOS it shows Apple's subscription sheet over the game, on the product's subscription group from
        /// iOS 17, and queries the subscriptions again when it closes.
        static void openSubscriptionManagement(const std::string& productId = "");
        // Messages about subscription payment problems, which iOS shows by itself
        /// Lets Google Play show its messages about subscription payment problems, such as a declined card.
        /// When the player fixes the payment, subscription purchases are queried again, and
        /// `onPurchaseUpdated` reports the subscription without `suspended`. It does nothing on iOS, which
        /// shows these messages by itself.
        static void showInAppMessages();

        static FunctionSubscribe<void(BillingResponse, std::string)> onInitialized;
        static FunctionSubscribe<void()> onDisconnected;
        static FunctionSubscribe<void(BillingResponse, std::string)> onProductsQueried;
        static FunctionSubscribe<void(PurchaseDetails)> onPurchaseUpdated;
        // productId of the failed purchase flow, empty when unknown
        static FunctionSubscribe<void(std::string, BillingResponse, std::string)> onPurchaseFailed;
        static FunctionSubscribe<void(ProductType, BillingResponse, std::string)> onPurchasesQueried;
        static FunctionSubscribe<void(std::string, BillingResponse, std::string)> onPurchaseAcknowledged;
        static FunctionSubscribe<void(std::string, BillingResponse, std::string)> onPurchaseConsumed;

        // Platform callbacks, safe from any thread
        static void systemInitialized(BillingResponse response, const std::string& message);
        static void systemDisconnected();
        static void systemProductsQueried(BillingResponse response, const std::string& message, const std::vector<ProductDetails>& queried);
        static void systemPurchaseUpdated(const PurchaseDetails& purchase);
        static void systemPurchaseFailed(const std::string& productId, BillingResponse response, const std::string& message);
        static void systemPurchasesQueried(ProductType type, BillingResponse response, const std::string& message, const std::vector<PurchaseDetails>& owned);
        static void systemPurchaseAcknowledged(const std::string& purchaseToken, BillingResponse response, const std::string& message);
        static void systemPurchaseConsumed(const std::string& purchaseToken, BillingResponse response, const std::string& message);

        // Reads the products and purchases the platform wrappers send as JSON
        static std::vector<ProductDetails> productsFromJson(const std::string& json);
        static std::vector<PurchaseDetails> purchasesFromJson(const std::string& json);
    };

}

#endif //INAPPPURCHASE_H
