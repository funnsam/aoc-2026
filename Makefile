r: $t
	./$t

cc: $t.cpp
	cat $< | termux-clipboard-set

%.cpp: default.cpp
	cp -n $< $@

%: %.cpp
	g++ $^ -o $@ -std=c++14 -O0 -pipe -s -Wpedantic -Wconversion

.PHONY: new

Makefile: Makefile.cpp
	@ true
Makefile.cpp: default.cpp
	@ true
