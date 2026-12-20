weebrot: weebrot.cpp
	g++ -std=c++17 -O3 -march=native -ffast-math weebrot.cpp -o weebrot
run: weebrot
	g++ -std=c++17 -O3 -march=native -ffast-math weebrot.cpp -o weebrot
	./weebrot

