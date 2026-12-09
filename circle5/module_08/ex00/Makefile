NAME = a
SRC = main.cpp
OBJ = main.o
HEADERS = easyfind.hpp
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
