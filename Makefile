NAME = webserv
PATH_SRC = ./src/
PATH_OBJ = ./objs/
LIBS_DIR = ./libs/
LIBS = -L$(LOGGER_DIR) -llogger
CXX = clang++
CXXFLAGS = -g3 -Wall -Wextra -Werror -std=c++98 -I./includes/ -fPIE
RM = rm -rf

SRC = $(wildcard $(PATH_SRC)*.cpp) $(wildcard $(PATH_SRC)config/*.cpp) $(wildcard $(PATH_SRC)methods/*.cpp)
OBJS = $(SRC:$(PATH_SRC)%.cpp=$(PATH_OBJ)%.o)

################ LOGGER #################

LOGGER_DIR = $(LIBS_DIR)Logger/
LOGGER_HEADERS = $(LOGGER_DIR)includes/
LOGGER = $(LOGGER_DIR)liblogger.a

all: $(NAME)

$(PATH_OBJ):
	mkdir -p $@ $@/config $@/methods $@cgi-bin

$(LOGGER):
	make -sC $(LOGGER_DIR)

$(PATH_OBJ)%.o: $(PATH_SRC)%.cpp | $(PATH_OBJ)
	$(CXX) -c $(CXXFLAGS) -I$(LOGGER_HEADERS) $< -o $@

$(NAME): $(LOGGER) $(OBJS)
	$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME) $(LIBS)

clean:
	make -sC $(LOGGER_DIR) clean
	$(RM) $(PATH_OBJ)
	$(RM) ./logs

fclean: clean
	make -sC $(LOGGER_DIR) fclean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
