NAME = webserv

FLAG = -Wextra -Werror -Wall -std=c++98

SRC = main.cpp

#HDR = 

OBJ = $(SRC:.cpp=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	c++ $(FLAG) $< -o $@

%.o : %.cpp
	c++ $(FLAG) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME)

re : fclean all