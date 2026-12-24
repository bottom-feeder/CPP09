#===VARIABLES=====

CXX      := c++

CXXFLAGS := -Wall -Wextra -Werror -std=c++98

NAME     := RPN

SRC      := main.cpp \
            RPN.cpp

OBJ      := $(SRC:.cpp=.o)

HPP      := RPN.hpp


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