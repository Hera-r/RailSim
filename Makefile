NAME		= simulation

SRC_DIR		= src
HDR_DIR		= header

SRCS		= $(SRC_DIR)/main.cpp \
			  $(SRC_DIR)/Node.cpp \
			  $(SRC_DIR)/Train.cpp \
			  $(SRC_DIR)/FileParser.cpp \
			  $(SRC_DIR)/TrainStates.cpp \
			  $(SRC_DIR)/EventGenerator.cpp \
			  $(SRC_DIR)/Pathfinder.cpp \
			  $(SRC_DIR)/OutputWriter.cpp \
			  $(SRC_DIR)/Simulation.cpp

OBJS		= $(SRCS:.cpp=.o)

CXX			= c++
RM			= rm -f
CXXFLAGS	= -Wall -Wextra -Werror -std=c++11 -I $(HDR_DIR)

$(NAME): $(OBJS)
		$(CXX) $(CXXFLAGS) $(OBJS) -o $(NAME)

all: $(NAME)

clean:
		$(RM) $(OBJS)

fclean: clean
		$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re