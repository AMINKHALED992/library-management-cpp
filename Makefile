run: library
	./library
library: main.cpp
	g++ -std=c++17 -Wall -Wextra -o library main.cpp
clean:
	rm -f library
