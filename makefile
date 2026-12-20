mandelbrot: mandelbrot.cpp
	g++ -std=c++17 -O3 -march=native -ffast-math mandelbrot.cpp -o mandelbrot
run: mandelbrot
	g++ -std=c++17 -O3 -march=native -ffast-math mandelbrot.cpp -o mandelbrot
	./mandelbrot

