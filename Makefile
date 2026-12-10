ls: ls.c
	gcc -Wall -Wextra -O0 ls.c -o ls

clean:
	rm -f ls

.PHONY: clean