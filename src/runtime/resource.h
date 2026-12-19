#pragma once

#include <functional>

namespace segfault::core {

    template <typename T>
    class Resource {
    public:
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
