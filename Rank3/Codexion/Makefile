NAME = codexion

CC = cc

CFLAGS = -Wall -Wextra -Werror -pthread
DEPFLAGS = -MMD -MP
CPPFLAGS = -Iinclude -Isrc/parse -Isrc/utils -Isrc/error -Isrc/debug -Isrc/compile -Isrc/compile/coder -Isrc/compile/dongle
CPPFLAGS += -Isrc/simulation -Isrc/compile/burnout -Isrc/compile/scheduler

ARGS ?= 4 410 200 200 200 5 50 fifo

SRCS = src/main.c \
       src/parse/parse.c \
       src/parse/validate.c \
       src/parse/convert.c \
       src/error/error.c \
       src/parse/ingest.c \
       src/compile/coder/coder.c src/compile/coder/cogergen.c \
       src/simulation/simulation.c src/simulation/start.c \
       src/simulation/event.c src/compile/burnout/monitor.c src/simulation/wait.c \
       src/compile/dongle/request.c src/compile/scheduler/heap.c \
       src/utils/isnum.c \
       src/utils/time.c

OBJS = $(SRCS:.c=.o)
DEPS = $(OBJS:.o=.d)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) $(DEPFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(DEPS)

fclean: clean
	rm -f $(NAME)

re:
	$(MAKE) fclean
	$(MAKE) all

run: all
	./$(NAME) $(ARGS)

-include $(DEPS)

.PHONY: all clean fclean re run