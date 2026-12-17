alias d='g++ -std=c++20 -O2 -Wall -Wextra -Wconversion -Wfatal-errors -g -DDEBUG -D_GLIBCXX_DEBUG -fsanitize=undefined,address'
alias r='g++ -std=c++20 -O2 -Wall'
alias mk='for x in {A..O}; do mkdir -p $x && cp template.cpp $x/main.cpp && touch $x/in.txt; done'
