CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Werror -pedantic -g

TARGET1 = lab10

SRC1 = lab10.cpp

$(TARGET1): $(SRC1)
	$(CXX) $(CXXFLAGS) $(SRC1) -o $(TARGET1)

$(TARGET2): $(SRC2)
	$(CXX) $(CXXFLAGS) $(SRC2) -o $(TARGET2)

all: $(TARGET1) $(TARGET2)

run6: $(TARGET1)
	./$(TARGET1)

run5: $(TARGET2)
	./$(TARGET2)

run: run6

clean:
	rm -f $(TARGET1) $(TARGET2)
	rm -rf *.dSYM

imlazy: #Deletes it, makes a new one, then pipes in the first .txt file it finds. Since im lazy
	rm -f $(TARGET1)
	rm -rf *.dSYM
	$(CXX) $(CXXFLAGS) $(SRC1) -o $(TARGET1)
	@echo "Looking for .txt files..."
	@TXTFILE=$$(ls *.txt 2>/dev/null | head -1); \
	if [ -n "$$TXTFILE" ]; then \
		echo "Found: $$TXTFILE"; \
		(echo "$$TXTFILE"; cat) | ./$(TARGET1); \
	else \
		echo "No .txt files found, running program normally..."; \
		./$(TARGET1); \
	fi

.PHONY: all run clean imlazy