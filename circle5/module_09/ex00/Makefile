NAME = btc
CXXFLAGS = -Wall -Wextra -Werror -I. -std=c++98
CXX = c++

SRC = main.cpp #BitcoinExchange.cpp
HEADERS = #BitcoinExchange.hpp
OBJ = main.o #BitcoinExchange.o

all: $(NAME)

$(NAME): $(OBJ) # $(HEADERS)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: $(NAME) all clean fclean re
