#include "core/segfault.h"

class EditorApplication {
public:
    EditorApplication() = default;

    ~EditorApplication() = default;

    int init() {
        if (mState != Invalid) {
            return -1;
        }
        mState = Running;

        return 0;
    }

    int parseArguments(int argc, char *argv[]) {
        if (argc == 1) {
            return 0;
        }

        for (int numArgs=0; numArgs < argc; ++numArgs) {
            const char *arg = argv[numArgs];
            assert(arg != nullptr);
            std::string_view argView(arg);
            if (argView == "-w") {
                if (numArgs + 1 < argc) {
                    mConfig.mWidth = std::stoi(argv[numArgs + 1]);
                } else {
                    mConfig.mWidth = 1280;
                    return -1;
                }
                ++numArgs;
            } else if (argView == "-h") {
                if (numArgs + 1 < argc) {
                    mConfig.mWidth = std::stoi(argv[numArgs + 1]);
                } else {
                    mConfig.mWidth = 1280;
                    return -1;
                }
                ++numArgs;
            }
        }

        return 0;
    }

    int mainLoop() {
        while (mState == Running) {
            //
        }

	return 0;
    }

    int release() {
        if (mState != Running) {
            return -1;
        }
        mState = Shutdown;

        return 0;
    }

private:
    enum State {
        Invalid = -1,
        Running,
        Shutdown,
        Count
    } mState{Invalid};

    struct config {
        int32_t mWidth{1280};
        int32_t mHeight{720};
    } mConfig;
};

int main(int argc, char *argv[]) {
    EditorApplication app;
    int retCode = app.init();
    if (retCode != 0) {
        return retCode;
    }

    retCode = app.parseArguments(argc, argv);
    if (retCode != 0) {
        return retCode;
    }

    retCode = app.mainLoop();
    if (retCode != 0) {
        return retCode;
    }

    return app.release();
}
