all:
	gcc iota.c -o iota -Wall -O3 -no-pie
$(OBJS):

size:
	@gcc -fpreprocessed -dD -P -E iota.c | tr '\n' ' ' | sed 's/[ \t]//g' | wc -c
