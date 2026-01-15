build:
	rm -f app.exe
	gcc app.c MinPopVote.c -o app.exe

run:
	./app.exe

run_quiet:
	./app.exe -q

valgrind:
	valgrind -s --tool=memcheck --leak-check=yes --track-origins=yes ./app.exemak

run_fast: 
	./app.exe -f

run_testval1: 
	./app.exe -f -y 1888

run_testval2: 
	./app.exe -f -q -y 1980

built_test: 
	rm -f test.exe
	gcc test.c MinPopVote.c -o test.exe
run_test:
	./test.exe

clean:
	rm -f app.exe test.exe
