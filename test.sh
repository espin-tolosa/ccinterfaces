#!/bin/bash

make all

find . -type f -name 'tst*.out' -exec ./{} \;
