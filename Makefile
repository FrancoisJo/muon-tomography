CXX = g++
CXXFLAGS = -Wall -std=c++17 -Iinclude

SRC = src/muon.cpp src/detecteur.cpp src/objet.cpp src/histogramme.cpp src/reconstruction.cpp main.cpp
OBJ = $(patsubst %.cpp, build/%.o, $(notdir $(SRC)))

TARGET = build/muon_tomographie

all: build output $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

build/%.o: src/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

build/main.o: main.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

build:
	mkdir -p build

resultat:
	mkdir -p resultat

clean:
	rm -f build/*.o $(TARGET)

zip:
	tar -czf ../JF_muon_tomographie.tar.gz \
	--exclude='*.tar.gz' \
	.

.PHONY: all clean zip build output