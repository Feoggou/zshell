#!/bin/bash

for x in $(find tests -name "*.py"); do
    python3 $x
done

