NAME = m
SRC = main.cpp
OBJ = main.o
HEADERS = MutantStack.hpp  MutantStack.tpp
CXXFLAGS = -Wall -Wextra -Werror -I. -std=c++98
CXX = c++

all: $(NAME)

$(NAME): $(SRC) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(NAME)

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
