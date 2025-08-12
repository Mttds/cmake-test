# cmake-test

## docker container with ubuntu image

```
docker run -d -t --name cmake-test ubuntu
```

Attach a VS Code session to it with the Dev Containers extension.

Install C/C++ Extension Pack inside the container in the VS Code session attached (it will create a .vscode-server folder under the /root folder)

Update the packages inside the container and install cmake and build-essential (for compiler, etc):

```
apt update && apt install cmake build-essential
```

Check GNU Compiler Collection (gcc) and the C++ compiler (g++) versions plus the default C++ standard used (e.g. C++11, ...):

```
gcc --version
g++ --version
```

## project build

Create a project folder (e.g. test) inside the container (under the home in /root) and create build, src, include folders under it:

```
mkdir -p test && mkdir test/{build,src,include}
```

Invoke cmake from the build folder:

```
cd test/build && cmake ..
```

This will create all the cmake files needed for compilation under the build folder

## project compilation

Call make under build to compile the project using cmake build files.

```
cd test/build && make
```

The executable will be generated under the build folder.

## install a 3rd party library

```
apt install libeigen3-dev
```

In cmake we can find it with: `find_package(Eigen3 REQUIRED)`

In `C/C++: Edit Configurations (JSON)` (bring up with ctrl-shift-p) we can add the compile commands generated with `set(CMAKE_EXPORT_COMPILE_COMMANDS ON)` under the build folder by adding the key "compilerCommands" and the path relative to the VS Code folder

```
{
    "configurations": [
        {
            "name": "Linux",
            "includePath": [
                "${workspaceFolder}/**"
            ],
            "defines": [],
            "compilerPath": "/usr/bin/gcc",
            "cStandard": "c17",
            "cppStandard": "gnu++17",
            "intelliSenseMode": "linux-gcc-x64",
            "compileCommands": "test/build/compile_commands.json"
        }
    ],
    "version": 4
}
```

# installing and using our package

From the build folder. -DCMAKE_INSTALL_PREFIX=install will instruct make to install it under the the install folder (under build)

```
cmake -DCMAKE_INSTALL_PREFIX=install ..
make install
```

```
root@890d3bba806c:~/test/build# cmake -DCMAKE_INSTALL_PREFIX=install ..
-- Configuring done (0.0s)
-- Generating done (0.0s)
-- Build files have been written to: /root/test/build
root@890d3bba806c:~/test/build# make install
[ 50%] Built target sum
[ 75%] Building CXX object CMakeFiles/hello.dir/src/hello.cpp.o
[100%] Linking CXX executable hello
[100%] Built target hello
Install the project...
-- Install configuration: ""
-- Installing: /root/test/build/install/include
-- Installing: /root/test/build/install/include/sum.h
-- Installing: /root/test/build/install/lib/libsum.a
-- Installing: /root/test/build/install/lib/cmake/sum/sum-targets.cmake
-- Installing: /root/test/build/install/lib/cmake/sum/sum-targets-noconfig.cmake
-- Installing: /root/test/build/install/lib/cmake/sum/sum-config.cmake
```

To test it create the directory test-client under the home: `mkdir -p /root/test-client && mkdir -p /root/test-client/build`

Make a new CMakeLists.txt and invoke (from the build dir) it by specifying where our lib is: `cmake -DCMAKE_INSTALL_PREFIX=/root/test/build/install ..`

Now invoke make to compile it: `make`

```
root@890d3bba806c:~/test-client/build# cmake -DCMAKE_INSTALL_PREFIX=/root/test/build/install ..
-- Configuring done (0.0s)
-- Generating done (0.0s)
-- Build files have been written to: /root/test-client/build
root@890d3bba806c:~/test-client/build# make
[ 50%] Building CXX object CMakeFiles/client.dir/src/client.cpp.o
[100%] Linking CXX executable client
[100%] Built target client
root@890d3bba806c:~/test-client/build# ./client
sum = 43.5
root@890d3bba806c:~/test-client/build#
```

# copy from the docker container locally

```
docker cp cmake-test:/root/test ./test
docker cp cmake-test:/root/test-client ./test-client
docker cp cmake-test:/root/.vscode ./.vscode
```

Init the repo and commmit:

```
git init
git add .
git commit -m "first commit"
git branch -M main
git remote add origin https://github.com/Mttds/cmake-test.git
git push -u origin main
```
