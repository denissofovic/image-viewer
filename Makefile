CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

INC = -I/opt/homebrew/include/SDL2
LIB = -L/opt/homebrew/lib -lSDL2

SRC = main.cpp
OBJ = $(SRC:.cpp=.o)
EXE = iviewer

all: $(EXE)

$(EXE): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(EXE) $(OBJ) $(LIB)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

clean:
	rm -f $(OBJ) $(EXE)

.PHONY: all clean
