CXX ?= g++
LOGS = data/reducible/logs
# -fopenmp only if the compiler accepts it (Apple clang does not); without it the
# searches run on one thread.
OPENMP := $(shell echo 'int main(){}' | $(CXX) -fopenmp -x c++ - -o /dev/null 2>/dev/null && echo -fopenmp)

# Fast checks. Nothing under data/ is written.
check: reducible/bfs
	python3 scripts/check_oeis.py 40
	python3 reducible/verify.py data/reducible/*.json
	sh scripts/check_small.sh

# The three exhaustive runs behind M(7,2) <= 19 (minutes, up to 1.7 GB each).
check-m7: reducible/bfs
	@for c in 1 14 21; do \
	  ./reducible/bfs 7,7 20 0 7 $$c | diff - $(LOGS)/Z7x2_K20_start_0_7_$$c.log \
	    && echo "OK start 0 7 $$c: matches $(LOGS)/Z7x2_K20_start_0_7_$$c.log" || exit 1; \
	done

# M(Z/3 x Z/3 x Z/9) <= 26 (about a minute on 4 cores), plus the positive control of the
# brute-force cross-check.  The full cross-check is `reducible/slices_check 4` (~30 min).
check-v3: reducible/slices reducible/slices_check reducible/tricaps reducible/tricaps19
	./reducible/slices 27 4 | diff - $(LOGS)/slices_K27.log && echo "OK slices 27: matches $(LOGS)/slices_K27.log"
	./reducible/slices_check 1 control-only
	./reducible/tricaps 3 data/caps/AG33_cap9.txt 2 2>/dev/null | diff - $(LOGS)/tricaps_n3.log && echo "OK tricaps 3: matches $(LOGS)/tricaps_n3.log"
	./reducible/tricaps19 3 data/caps/AG33_cap9.txt 2 | diff - $(LOGS)/tricaps19_n3.log && echo "OK tricaps19 3: matches $(LOGS)/tricaps19_n3.log"

# M((Z/3)^3 x Z/9) <= 59 (about 20 minutes on 8 cores, 1 GB).
check-v4: reducible/tricaps
	./reducible/tricaps 4 data/caps/AG43_cap20.txt 8 2>/dev/null | diff - $(LOGS)/tricaps_n4.log && echo "OK tricaps 4: matches $(LOGS)/tricaps_n4.log"

# M((Z/3)^3 x Z/9) <= 58 (about 70 minutes on 8 cores, 1 GB).
check-g4: reducible/tricaps19
	./reducible/tricaps19 4 data/caps/AG43_cap20.txt 8 | diff - $(LOGS)/tricaps19_n4.log && echo "OK tricaps19 4: matches $(LOGS)/tricaps19_n4.log"

# M(9,2) <= 30.  K = 32..36 take about 5 minutes on 8 cores; K = 31, the run that gives
# the bound, takes about 35 minutes more (make check-m9 FULL=1).
check-m9: reducible/cosets9
	@for k in 36 35 34 33 32 $(if $(FULL),31); do \
	  ./reducible/cosets9 $$k | diff - $(LOGS)/cosets9_K$$k.log \
	    && echo "OK cosets9 $$k: matches $(LOGS)/cosets9_K$$k.log" || exit 1; \
	done

reducible/slices reducible/slices_check reducible/tricaps reducible/tricaps19 reducible/cosets9: %: %.cpp
	$(CXX) -O2 $(OPENMP) -o $@ $<

reducible/bfs: reducible/bfs.cpp
	$(CXX) -O2 -o $@ $<

.PHONY: check check-m7 check-v3 check-v4 check-g4 check-m9
