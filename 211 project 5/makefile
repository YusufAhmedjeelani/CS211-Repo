build:
	rm -f a.out
	gcc main.c -o a.out

run:
	./a.out
	
valgrind:
	rm -f a.out
	valgrind -s --tool=memcheck --leak-check=yes --track-origins=yes ./a.out

clean:
	rm -f a.out

runfile:
	./a.out < input.txt


