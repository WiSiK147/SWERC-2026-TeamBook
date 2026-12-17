for ((i=1;;i++)); do
  ./gen $i > in && ./slow < in > out1 && ./fast < in > out2
  diff -w out1 out2 || break
  echo "OK $i"
done