#!/usr/bin/zsh

if [[ -n $1 ]]; then
  var=$1
else
  read -p 'Enter var : ' var
fi
echo "var : $var"
