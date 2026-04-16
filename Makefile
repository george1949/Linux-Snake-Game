all:
	arm-linux-gcc ./src/*.c -o ./bin/snake -I ./include -L ./lib -pthread -lm