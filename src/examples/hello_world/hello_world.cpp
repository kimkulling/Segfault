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
#include "common/examplebase.h"
#include "renderer/rendercore.h"
#include "renderer/cubegenerator.h"

#include <vector>

namespace {

using segfault::examples::ExampleBase;
using segfault::examples::ExampleConfig;

using namespace segfault::renderer;

//-------------------------------------------------------------------------------------------------
/// @class HelloWorld
/// @brief The minimal Segfault example: Will open a window and clear the frame every loop.
//-------------------------------------------------------------------------------------------------
class HelloWorld final : public ExampleBase {
public:
    HelloWorld() :
            ExampleBase(ExampleConfig{
				"hello_world", 			// Application name
				"hello, world!", 		// Windows title
				50, 50, 800, 600, 		// Windows resolution
				false}) {				// No fullscreen
        // empty
    }

protected:
	bool onSetup() override {
		CubeGenerator cubeGenerator;
        Mesh *mesh = cubeGenerator.generate(1.0f, { 0.0f, 1.0f, 0.0f });

		// Register the primitive before initializing the renderer so the GPU
		// vertex/index buffers are built from this mesh (see RHI::init).
		ExampleBase::getApp().getRHI()->addPrimitive(*mesh);

        return ExampleBase::getApp().initRenderer();
	}
};

} // namespace

int main(int argc, char *argv[]) {
    HelloWorld example;
    return example.run(argc, argv);
}
