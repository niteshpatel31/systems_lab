until [[ -f log ]]; do #opposite of while loop
  echo "file does not exists"
  sleep 1
done
echo "file does exists"
