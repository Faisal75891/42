NAME = s
SRC = main.cpp Span.cpp
OBJ = main.o
HEADERS = Span.hpp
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
