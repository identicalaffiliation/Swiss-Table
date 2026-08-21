.PHONY: build
build:
	clang main.c table.c hash.c fingerprint.c  -o swiss-table

.PHONY: run
run:
	./swiss-table