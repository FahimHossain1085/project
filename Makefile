CXX_WIN = g++.exe
CXX_LINUX = g++
CXXFLAGS = -fdiagnostics-color=always -I./include
CPP_SRCS = $(wildcard src/*.cpp)
C_SRCS = src/glad.c

win:
	$(CXX_WIN) $(CXXFLAGS) $(CPP_SRCS) $(C_SRCS) -o ./build/main.exe -Llib -lglfw3 -lopengl32 -lgdi32
	./build/main.exe

linux:
	$(CXX_LINUX) $(CXXFLAGS) $(CPP_SRCS) $(C_SRCS) -o ./build/main -Llib -lglfw -lGL -lXrandr -lX11 -lrt -ldl
	./build/main