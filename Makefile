run:
	@cmake -S . -B build && cd build && make && ./minevortex

fmt:
	@find src/ -iname '*.hpp' -o -iname '*.cpp' | xargs clang-format -i

