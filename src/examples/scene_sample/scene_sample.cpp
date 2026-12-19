
#include "common/examplebase.h"
#include "renderer/rendercore.h"
#include "renderer/cubegenerator.h"

using segfault::examples::ExampleBase;
using segfault::examples::ExampleConfig;

using namespace segfault::renderer;

class SceneExample final : public ExampleBase {
public:
	SceneExample() :
		ExampleBase(ExampleConfig{
			"scene_example", 			// Application name
			"Scene Example", 		// Windows title
			50, 50, 800, 600, 		// Windows resolution
			false }) {				// No fullscreen
		// empty
	}

protected:
	bool onSetup() override {
		CubeGenerator cubeGenerator;
		Mesh mesh = cubeGenerator.generate(1.0f, { 0.0f, 1.0f, 0.0f });

		// Register the primitive before initializing the renderer so the GPU
		// vertex/index buffers are built from this mesh (see RHI::init).
		ExampleBase::getApp().getRHI()->addPrimitive(mesh);

		return ExampleBase::getApp().initRenderer();
	}
};

int main(int argc, char* argv[]) {
	SceneExample example;
	example.run(argc, argv);

	return 0;
}
