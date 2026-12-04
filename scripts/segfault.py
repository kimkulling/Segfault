#
import argparse
import sys
import pathlib
from abc import ABC, abstractmethod

class Cmd(ABC):
    @abstractmethod
    def execure(self, args):
        pass

def createCmd(name):
    print(f"Creating project '{name}'")
    return 0

def setupCmd(name):
    print(f"Setting up project '{name}'")
    return 0

def buildCmd(folder):
    print(f"Building project in folder '{folder}'")
    return 0

def getVersion():
    version_str = "v0.0.1"
    return version_str

def help():
    print(f"Segfault tool version " + getVersion())

def main():
    parser = argparse.ArgumentParser(prog='segfault', description='The SegFault tool')
    subparsers = parser.add_subparsers(dest='command', required=True)

    create_parser = subparsers.add_parser('create', help='Will create a new project')
    create_parser.add_argument('name', help='The name for the new project')

    setup_parser = subparsers.add_parser('setup', help='Will setup the project')
    setup_parser.add_argument('name', help='The name of the project to set up')

    build_parser = subparsers.add_parser('build', help='Will build the current project')
    build_parser.add_argument('folder', type=pathlib.Path, help='The folder to build')

    args = parser.parse_args()

    ret = 0
    if args.command == 'create':
        ret = createCmd(args.name)
    elif args.command == 'setup':
        ret = setupCmd(args.name)
    elif args.command == 'build':
        ret = buildCmd(args.folder)


    return ret

if __name__ == '__main__':
    ret = main()
    sys.exit(ret)
