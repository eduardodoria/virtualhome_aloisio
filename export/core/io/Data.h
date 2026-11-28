//
// Inspired by work of Jari Komppa in SoLoud audio engine
// https://sol.gfxile.net/soloud/file.html
// Modified by Eduardo Doria.
//

// (c) Eduardo Doria and contributors
// SPDX-License-Identifier: MIT

#ifndef DATA_H
#define DATA_H

#include "Export.h"
#include "FileData.h"
#include "File.h"

namespace doriax {

    /// An in-memory byte buffer that implements the `FileData` streaming interface. It can be loaded
    /// from a file path, from a raw byte pointer, or from another File object. Once loaded, it supports
    /// sequential read/write operations and random seek access.
    /// https://docs.doriax.org/reference/classes/data/
    class DORIAX_API Data: public FileData {

    protected:
        unsigned char *dataPtr;
        unsigned int dataLength;
        unsigned int offset;
        bool dataOwned;

        bool allocate(unsigned int aLength);

    public:
        Data();
        Data(unsigned char *aData, unsigned int aDataLength, bool aCopy=false, bool aTakeOwnership=true);
        Data(const char *aFilename);

        Data(const Data& d);
        Data& operator = (const Data& d);

        virtual ~Data();

        /// Returns non-zero (`true` in Lua) if the read cursor is at or past the end of the buffer.
        virtual int eof() override;
        /// Read or write `aBytes` bytes at the current cursor position. Returns the number of bytes
        /// actually transferred.
        virtual unsigned int read(unsigned char *aDst, unsigned int aBytes) override;
        /// Read or write `aBytes` bytes at the current cursor position. Returns the number of bytes
        /// actually transferred.
        virtual unsigned int write(unsigned char *aSrc, unsigned int aBytes) override;
        /// Returns the total size of the buffer in bytes.
        virtual unsigned int length() override;
        /// Moves the read/write cursor to `aOffset` bytes from the beginning. A negative offset counts back
        /// from the end, and the cursor always stays between the start and the end of the data.
        virtual void seek(int aOffset) override;
        /// Returns the current cursor position.
        virtual unsigned int pos() override;
        virtual unsigned char * getMemPtr();

        /// Loads data from a raw byte pointer, a file path, or a File object. The filename overload
        /// transparently reads packed `asset://`, `lua://`, and asset-relative paths in a native export.
        /// When `aCopy` is `true`, the data is duplicated into an internal buffer; when `aTakeOwnership` is
        /// `true`, the `Data` object takes ownership of the provided pointer. The `File` overload reads
        /// from the file's current position, and returns `FileErrors::INVALID_PARAMETER` when the file is
        /// not open. Lua has the filename overload only.
        unsigned int open(unsigned char *aData, unsigned int aDataLength, bool aCopy=false, bool aTakeOwnership=true);
        /// Loads data from a raw byte pointer, a file path, or a File object. The filename overload
        /// transparently reads packed `asset://`, `lua://`, and asset-relative paths in a native export.
        /// When `aCopy` is `true`, the data is duplicated into an internal buffer; when `aTakeOwnership` is
        /// `true`, the `Data` object takes ownership of the provided pointer. The `File` overload reads
        /// from the file's current position, and returns `FileErrors::INVALID_PARAMETER` when the file is
        /// not open. Lua has the filename overload only.
        unsigned int open(const char *aFilename);
        /// Loads data from a raw byte pointer, a file path, or a File object. The filename overload
        /// transparently reads packed `asset://`, `lua://`, and asset-relative paths in a native export.
        /// When `aCopy` is `true`, the data is duplicated into an internal buffer; when `aTakeOwnership` is
        /// `true`, the `Data` object takes ownership of the provided pointer. The `File` overload reads
        /// from the file's current position, and returns `FileErrors::INVALID_PARAMETER` when the file is
        /// not open. Lua has the filename overload only.
        unsigned int open(File *aFile);
    };
    
}


#endif
