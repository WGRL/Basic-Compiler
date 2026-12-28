main:
	g++ -g main.cpp src/*.cpp -I./headers/ --std=c++20

test:
	for f in tests/*/*.cpp; do g++ -g $$f src/*.cpp -I./headers/ --std=c++20 -o test.out && ./test.out; done
