cat > test.sh << 'EOF'
#!/bin/bash
# usage: ./test.sh <runs> <how many numbers> [strategy flag]
# example: ./test.sh 100 100 --medium
RUNS=${1:-100}
COUNT=${2:-100}
FLAG=${3:-}

for _ in $(seq "$RUNS"); do
    a=$(shuf -i 0-99999 -n "$COUNT" | tr '\n' ' ')
    out=$(./push_swap $FLAG $a)
    n=$(printf '%s\n' "$out" | grep -c .)
    r=$(printf '%s\n' "$out" | ./checker_linux $a)
    echo "$r $n"
done | awk '{s+=$2; if(NR==1||$2<min)min=$2; if(NR==1||$2>max)max=$2; if($1!="OK")ko++}
END {print "runs:",NR,"| KO:",ko+0,"| min:",min,"| avg:",s/NR,"| max:",max}'

if [ -z "$FLAG" ]; then
    echo "strategies used:"
    for _ in $(seq "$RUNS"); do
        a=$(shuf -i 0-99999 -n "$COUNT" | tr '\n' ' ')
        ./push_swap --bench $a 2>&1 >/dev/null | grep strategy
    done | sort | uniq -c
fi
EOF
chmod +x test.sh