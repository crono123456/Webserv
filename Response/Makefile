SRC =	test.cpp			\
		Response.cpp		\
		Evariable.cpp		\
		CgiProcess.cpp		\
		../teamFiles/Json.cpp	\
		../teamFiles/JsonValue.cpp

OSRC =	$(SRC:.cpp=.o)

FLAGS = -Wall -Wextra -Werror -std=c++98

NAME = myserver

all: $(NAME)

$(NAME): $(OSRC)
	c++ $(FLAGS) $^ -o $@

%.o: %.cpp Response.hpp
	c++ -c $(FLAGS) $< -o $@

clean:
	rm -f $(OSRC)

fclean: clean
	rm -f $(NAME)

re: fclean all
