NAME = a
SRC = main.cpp
OBJ = main.o
HEADERS = Array.hpp Array.tpp
CXXFLAGS = -Wall -Wextra -Werror -std=c++98 -I.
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
