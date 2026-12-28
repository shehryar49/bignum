#!/usr/bin/sh

for i in {2..500}; do
    ./test "$i" > my_result.txt
    python test.py "$i" > result.txt
    if diff -q result.txt my_result.txt > /dev/null; then
        echo "Test $i limbs: Passed "
    else
        echo "Test $i limbs: Failed"
        exit
    fi
done
