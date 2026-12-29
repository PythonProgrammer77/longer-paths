#!/usr/bin/env bash
set -eu
# Optional argument is how many of the seven parts to run in parallel.
workers=${1:-1}
test "$workers" -ge 1
test "$workers" -le 7
work=$(mktemp -d)
echo "New run in $work"
g++ -O3 -march=native -std=c++17 direct.cpp -o "$work/direct"
g++ -O3 -march=native -std=c++17 independent.cpp -o "$work/independent"
for k in 3 4;do
  g++ -O3 -march=native -std=c++17 -DK=$k reroute.cpp -o "$work/search$k"
done
"$work/direct" 5 < examples.txt > "$work/direct.log"
diff -u direct.log "$work/direct.log"
python3 construction.py > "$work/construction.txt"
diff -u construction.txt "$work/construction.txt"
"$work/direct" 5 <construction.txt > "$work/construction.log"
diff -u construction.log "$work/construction.log"
for n in {2..13};do "$work/independent" "$n" 2;done > "$work/independent.log"
for n in {2..22};do "$work/independent" "$n" 3;done >> "$work/independent.log"
diff -u independent.log "$work/independent.log"
for n in {2..22};do "$work/search3" "$n";done > "$work/reroute.log"
for n in {2..23};do "$work/search4" "$n";done >> "$work/reroute.log"
for n in {24..26};do
  pids=()
  for i in {0..6};do
    "$work/search4" "$n" "$i" 7 > "$work/$n-$i" &
    pids+=("$!")
    if [[ $((i+1)) -eq 7 || $(( (i+1) % workers )) -eq 0 ]];then
      for pid in "${pids[@]}";do wait "$pid";done
      pids=()
    fi
  done
  cat "$work/$n-"? >> "$work/reroute.log"
done
diff -u reroute.log "$work/reroute.log"
python3 tally.py 26 | diff -u totals.log -
