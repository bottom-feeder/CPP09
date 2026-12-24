#===VARIABLES=====

CXX      := c++

CXXFLAGS := -Wall -Wextra -Werror -std=c++98

NAME     := PmergeMe

SRC      := main.cpp \
            PmergeMe.cpp

OBJ      := $(SRC:.cpp=.o)

HPP      := PmergeMe.hpp


#===RECIPES======

all: $(NAME)

$(OBJ) : $(HPP) Makefile

$(NAME): $(OBJ)
	$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re