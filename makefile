Crypto_Currency_Simulator: main.cpp exchange.cpp utility.cpp
	g++ -o Simulator main.cpp exchange.cpp utility.cpp -Wall -std=c++23

clean:
	rm -f Simulator

.PHONY: clean
