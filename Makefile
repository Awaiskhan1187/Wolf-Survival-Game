CXX = g++
CXXFLAGS = -std=c++17 -I./libs/imgui -I./libs/imgui/backends -I/usr/include/SDL2 -I./src
LDFLAGS = -lSDL2 -lSDL2_image -lpthread

IMGUI_SRCS = $(wildcard libs/imgui/*.cpp) \
             $(wildcard libs/imgui/backends/*.cpp)

GAME_SRCS = $(wildcard src/*.cpp)

all: WolfSurvival

WolfSurvival: $(IMGUI_SRCS) $(GAME_SRCS)
	$(CXX) $(CXXFLAGS) $^ $(LDFLAGS) -o $@

clean:
	rm -f WolfSurvival

run: WolfSurvival
	./WolfSurvival

.PHONY: all clean run
