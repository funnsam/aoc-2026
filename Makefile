r: $t
	./$t

cc: $t.cpp
	cat $< | termux-clipboard-set

%.cpp: default.cpp
	cp -n $< $@

%: %.cpp
	if [ "$@" != "Makefile" ]; then \
		g++ $^ -o $@ -std=c++14 -O0 -pipe -s -Wpedantic -Wconversion; \
	fi

.PHONY: new
