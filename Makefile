NAME = webserv

FLAG = -Wextra -Werror -Wall -std=c++98

SRC = \
	main.cpp \
	Webserv.cpp \
	Config.cpp \
	parseListen.cpp \
	strIsDigit.cpp \
	splitString.cpp \
	checkSimilarity.cpp \
	Location.cpp

HDR = blue_prints.hpp

OBJ = $(SRC:.cpp=.o)

all : $(NAME)

$(NAME) : $(OBJ)
	c++ $(FLAG) $^ -o $@

%.o : %.cpp $(HDR)
	c++ $(FLAG) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME)

re : fclean all