# Hashes a file, ignoring all whitespace and comments. Use for
# verifying that code was correctly typed.
cpp-16 -dD -P -fpreprocessed | tr -d '[:space:]' | md5 -r | cut -c-6