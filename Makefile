CXX = g++
CXXFLAGS = -std=c++17 -Wall -Isrc
LIBS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
SRC = src/main.cpp src/Bird.cpp src/Pipe.cpp src/Game.cpp
OUT = build/FlappyBird

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(OUT) $(LIBS)

clean:
	rm -f $(OUT)
