default: 
	gcc v2.c -Llib -Iinclude -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o output
	./output
