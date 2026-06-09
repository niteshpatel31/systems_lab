#!/usr/bin/zsh-5.9
endl='\n'
file="student.data"
echo -n 'Enter your name : '
read name
echo -n 'Enter your aadhar : ' 
read aadhar
echo -n 'Enter your email : ' 
read email
echo -n 'Enter your number : '
read number

echo "Name : $name" >> $file 
echo "Aadhar : $aadhar" >> $file
echo "Email : $email" >> $file
echo "Number : $number" >> $file
echo $endl $endl >> $file
