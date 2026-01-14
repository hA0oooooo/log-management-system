CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
TARGET = loganalyzer
SOURCES = main.cpp LinkedList.cpp CircularQueue.cpp BST.cpp KMP.cpp UndoStack.cpp
OBJECTS = $(SOURCES:.cpp=.o)
HEADERS = LogEntry.h LinkedList.h CircularQueue.h BST.h KMP.h UndoStack.h

$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.cpp $(HEADERS)
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: clean

