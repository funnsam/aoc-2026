r: $t
	./$t

cc: $t.cpp
	cat $< | termux-clipboard-set

%.cpp: default.cpp
	cp -n $< $@

%: %.cpp
	g++ $^ -o $@ -std=c++14 -O0 -pipe -s -Wpedantic -Wconversion

.PHONY: new

default.cpp:

Makefile: Makefile.cpp

Makefile.cpp: default.cpp
