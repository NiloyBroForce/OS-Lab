
#!/usr/bin/env bash

factorial_iter(){

    local n="$1"
    local r=1

    while (( n > 1 )); do
        ((r=r*n))
        ((n--))
    done

    echo "$r"
}

factorial_recur(){
    local n="$1"

    if (( n <= 1 )); then
        echo 1
    else
        local prev
        prev=$(factorial_recur "$((n-1))")
        echo "$((n*prev))"
    fi
}

read -p "Enter a number: " num

res=$(factorial_recur "$num")

echo "Factorial of $num is $res"
