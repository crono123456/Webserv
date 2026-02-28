NAME = webserv

FLAG = -Wextra -Werror -Wall -std=c++98

SRC = \
	main.cpp \
	Webserv.cpp \
	Config.cpp \
	Block.cpp \
	strIsDigit.cpp \
	strIsSpace.cpp \
	splitString.cpp \
	parseListen.cpp \
	checkSimilarity.cpp \
	convertToBytes.cpp \
	checkPermission.cpp \
	fillVector.cpp \
	methodDirective.cpp \
	largeHeader.cpp \
	skipWhiteSapces.cpp \
	Json.cpp \
	JsonValue.cpp \
	Event.cpp \
	EventManager.cpp \
	request.cpp	\
	./Response/Response.cpp		\
	./Response/Evariable.cpp		\
	./Response/CgiProcess.cpp		\

HDR = multiplexing.hpp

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
