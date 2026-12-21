/*-----------------------------------------------------------------------------------------------
The MIT License (MIT)

Copyright (c) 2015-2026 Segfault by Kim Kulling

Permission is hereby granted, free of charge, to any person obtaining a copy of
this software and associated documentation files (the "Software"), to deal in
the Software without restriction, including without limitation the rights to
use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
the Software, and to permit persons to whom the Software is furnished to do so,
subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
-----------------------------------------------------------------------------------------------*/
#pragma once

#include <functional>

namespace segfault::core {

    //-------------------------------------------------------------------------------------------------
    ///	@ingroup    Runtime
    ///
	///	@brief	Template class for managing resources with automatic release functionality.
    //-------------------------------------------------------------------------------------------------
    template <typename T>
    class Resource {
    public:
        /// 
        using ReleaseFunc = std::function<void(T&)>;

		// Disable copy semantics to prevent accidental copying of resources
        Resource(const Resource&) = delete;
        Resource& operator=(const Resource&) = delete;

        explicit Resource(T resource, ReleaseFunc releaseFunc) : mResource(std::move(resource)), mReleaseFunc(std::move(releaseFunc)) {
			// empty
        }

        Resource(Resource&& other) noexcept : mResource(std::move(other.mResource)), mReleaseFunc(std::move(other.mReleaseFunc)) {
            other.mReleaseFunc = nullptr;
        }

        Resource& operator = (Resource&& other) noexcept {
            if (this != &other) {
                release();
                mResource = std::move(other.mResource);
                mReleaseFunc = std::move(other.mReleaseFunc);
                other.mReleaseFunc = nullptr;
            }

            return *this;
        }

        ~Resource() {
            release();
        }

        void release() {
            if (mReleaseFunc) {
                mReleaseFunc(mResource);
                mReleaseFunc = nullptr;
            }
        }

        T& get() noexcept { return mResource; }

        const T& get() const noexcept { return mResource; }

        explicit operator T& () noexcept { return mResource; }

        explicit operator const T& () const noexcept { return mResource; }

    private:
        T mResource;
        ReleaseFunc mReleaseFunc;
    };

} // namespace segfault::core
