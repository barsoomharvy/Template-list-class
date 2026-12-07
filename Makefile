CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
# AddressSanitizer catches memory errors (use-after-free, leaks) in tests
SANITIZE = -fsanitize=address,undefined -fno-omit-frame-pointer

demo: demo.cpp employee.cpp nodedata.cpp list.h employee.h nodedata.h
	$(CXX) $(CXXFLAGS) -o $@ demo.cpp employee.cpp nodedata.cpp

tests: tests.cpp employee.cpp list.h employee.h
	$(CXX) $(CXXFLAGS) $(SANITIZE) -o $@ tests.cpp employee.cpp

# Runs each test in its own process so one crash doesn't hide other results.
test: tests
	@failed=0; for t in $$(./tests --list); do \
		if ./tests $$t > .test.log 2>&1; then echo "PASS $$t"; \
		else echo "FAIL $$t"; grep -m3 -E "FAILED|ERROR: AddressSanitizer|runtime error" .test.log | sed 's/^ */    /'; failed=1; fi; \
	done; rm -f .test.log; exit $$failed

run: demo
	./demo

clean:
	rm -f demo tests .test.log

.PHONY: test run clean
