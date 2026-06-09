#!/usr/bin/env bash

if ((10-10)); then
  echo "arthmetic expr was eval successfully."
elif((false)); then 
  echo "arthmetic expr was not eval."
else 
  echo "none of those ran perfectly."
fi
