CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2
TARGET   := huffpress
SRCS     := main.cpp huffman.cpp compressor.cpp decompressor.cpp utils.cpp
OBJS     := $(SRCS:.cpp=.o)

.PHONY: all clean run-demo

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c -o $@ $<

# Quick smoke-test: compress sample.txt → out.huff → recovered.txt
run-demo: all
	@echo "hello huffman world" > sample.txt
	./$(TARGET) -c sample.txt sample.huff
	./$(TARGET) -d sample.huff recovered.txt
	@echo "--- diff (empty = lossless) ---"
	@diff sample.txt recovered.txt && echo "PASS: files identical" || echo "FAIL"

clean:
	rm -f $(OBJS) $(TARGET) sample.txt sample.huff recovered.txt
