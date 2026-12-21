#pragma once

#include "core/segfault.h"
#include "core/segfaultexception.h"
#include "cppcore/Container/TArray.h"
#include "renderer/RHI.h"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/quaternion.hpp>

#include <unordered_map>

namespace segfault::scene {

    struct Entity {
        core::guid id{0};

        bool isValid() const {
            return id != 0;
        }

        bool operator ==(const Entity& other) const {
            return id == other.id;
        }
    };

    // Component storage using dense arrays with entity mapping
    template<typename T>
    class ComponentPool {
    public:
        T& add(Entity entity) {
            auto it = mEntityToIndex.find(entity.id);
            if (it != mEntityToIndex.end()) {
                return mDense[it->second];
            }
            const uint32_t idx = static_cast<uint32_t>(mDense.size());
            mEntityToIndex[entity.id] = idx;
            mIndexToEntity.push_back(entity);
            mDense.push_back(T{});
            return mDense[idx];
        }

        T* get(Entity entity) {
            auto it = mEntityToIndex.find(entity.id);
            return it == mEntityToIndex.end() ? nullptr : &mDense[it->second];
        }

        void remove(Entity entity) {
            auto it = mEntityToIndex.find(entity.id);
            if (it != mEntityToIndex.end()) {
                uint32_t idx = it->second;
                // Swap with last element for O(1) removal
                if (idx < mDense.size() - 1) {
                    std::swap(mDense[idx], mDense.back());
                    mEntityToIndex[mIndexToEntity.back().id] = idx;
                    mIndexToEntity[idx] = mIndexToEntity.back();
                }
                mDense.pop_back();
                mIndexToEntity.pop_back();
                mEntityToIndex.erase(it);
            }
        }

        bool has(Entity entity) const {
            return mEntityToIndex.find(entity.id) != mEntityToIndex.end();
        }

        std::vector<T>& data() { return mDense; }
        const std::vector<T>& data() const { return mDense; }

    private:
        std::vector<T> mDense;
        std::vector<Entity> mIndexToEntity;
        std::unordered_map<core::guid, uint32_t> mEntityToIndex;
    };

    struct TransformComponent {
        glm::vec3 mPosition{0.0f};
        glm::quat mRotation{1.0f, 0.0f, 0.0f, 0.0f};
        glm::vec3 mScale{1.0f};
        glm::mat4 mWorld{1.0f};   // cached, recomputed by TransformSystem
        Entity    mParent{};      // for hierarchy
    };

    struct Triangle {
        glm::vec2 v0;
        glm::vec2 v1;
        glm::vec2 v2;
    };

    struct RenderMesh {
        core::guid mMeshHandle{0};
        core::guid mMaterialHandle{0};
        bool mVisible{true};
		
        // Cache
        Triangle* mTriangles{nullptr};
		size_t mTriangleCount{0};

		void addTriangles(Triangle *triangles, size_t count) {
			if (triangles == nullptr || count == 0) {
				return;
			}

			mTriangles = triangles;
			mTriangleCount = count;
		}
    };

    class Scene {
    public:
        ~Scene() = default;
        void destroyEntity(Entity e);

        template <typename T> T &addComponent(Entity e);
        template <typename T> T *getComponent(Entity e);
        template <typename T> ComponentPool<T> &pool();

        void update(float deltaTime);   // runs systems in order
        void render(renderer::RHI &rhi);

    private:
        ComponentPool<TransformComponent> mTransformPool;
        ComponentPool<RenderMesh> mMeshRendererPool;
    };

    /// @brief Represents a rendering frame with methods to begin, submit, and end the frame.
    struct Frame {
        void begin();
        void submit();
        void end();
    };

    inline void Frame::begin() {
        // Implementation for beginning a frame
    }

    inline void Frame::submit() {
        // Implementation for submitting a frame
    }

    inline void Frame::end() {
        // Implementation for ending a frame
    }


} // namespace segfault::scene
