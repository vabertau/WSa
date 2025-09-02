NAME = liblogger.a
PATH_SRC = ./src/
PATH_OBJ = ./objs/
OBJS = $(SRC:$(PATH_SRC)%.cpp=$(PATH_OBJ)%.o)
INCLUDES = -I./includes/
CFLAGS = -Wall -Wextra -Werror --std=c++98 -g -fPIE
RM = rm -rf

SRC = $(addprefix $(PATH_SRC), ConsoleLogger.cpp FileLogger.cpp MultiLogger.cpp)

all: $(NAME)

$(PATH_OBJ)%.o: $(PATH_SRC)%.cpp | $(PATH_OBJ)
	clang++-12 -c $(CFLAGS) $(INCLUDES) $< -o $@

$(NAME): $(OBJS) 
	ar rcs $(NAME) $(OBJS)

$(PATH_OBJ):
	mkdir -p $@

clean:
	$(RM) $(PATH_OBJ)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
