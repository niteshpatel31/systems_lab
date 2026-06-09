#!/usr/bin/env bash

words=$(grep d ../data/dict)

i=0
for word in $words; do 
  ((i++))
  echo "$i"
done

echo "$i words found."
