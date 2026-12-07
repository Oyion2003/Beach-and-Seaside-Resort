# Windows (MinGW-w64), macOS (Homebrew freeglut) and Linux
CXX      ?= g++
CXXFLAGS ?= -std=c++11 -O2 -Wall
CXXFLAGS += -Iinclude -Icompatibility
SRC      := $(wildcard src/*.cpp) $(wildcard src/member*/*.cpp)
OBJ      := $(SRC:.cpp=.o)

ifeq ($(OS),Windows_NT)
  TARGET := BeachResort.exe
  LIBS   := -lfreeglut -lopengl32 -lglu32
else ifeq ($(shell uname -s),Darwin)
  BREW     := $(shell brew --prefix 2>/dev/null)
  TARGET   := BeachResort
  CXXFLAGS += -I$(BREW)/include -DGL_SILENCE_DEPRECATION
  LIBS     := -L$(BREW)/lib -lglut -framework OpenGL
else
  TARGET := BeachResort
  LIBS   := -lglut -lGLU -lGL -lm
endif

all: $(TARGET)
$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $@ $(LIBS)
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@
clean:
	rm -f $(OBJ) $(TARGET)
