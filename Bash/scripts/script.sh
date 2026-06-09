#!/usr/bin/zsh

endl='\n'
name="FRIDAY"
day=30
month="Jan"
year=2026
system=$(uname)
sys_info=$(uname -a)
echo "Hello $name"
echo "Date : $day $month $year"
echo "Your System is $system" $endl $endl
echo "$sys_info" |tr ' ' '\n'
