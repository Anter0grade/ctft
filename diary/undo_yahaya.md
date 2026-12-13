link: https://learn.cylabacademy.org/library/766?page=1&category=5

# Undo

what we learn:

print b64 string to term
`echo "string" | base64`

print & decode b64 string
`echo "string" | base64 -d`

print & switch single char
`echo "flag(A_f3a*893_32) | tr '()' '{}'"`
prints:
>flag{A_f3a*893_32}

OR

`echo "hello world" | tr 'a-z' 'A-z'`

rot13 using tr
`echo "hello world" | tr 'A-Za-z' 'N-ZA-Mn-za-m'`
