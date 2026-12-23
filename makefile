SRC_FILES := $(wildcard *.cpp)
SRC_FILES := $(filter-out client.cpp, $(SRC_FILES))

APP = server

server: $(SRC_FILES)
	g++ $(SRC_FILES) -o $(APP)

clean:
	rm $(APP)

.PHONY: clean