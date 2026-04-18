CC=g++
CFLAGS=-lm
DEPS=Data.hpp Docente.hpp Ocorrencia.hpp Publicacao.hpp
SRCS=Data.cpp Docente.cpp Ocorrencia.cpp Publicacao.cpp main.cpp
OBJS = $(patsubst %.cpp, %.o, $(SRCS))
EXEC=prog

%.o : %.c
	${CC} -c ${FLAGS} $< -o $@

run: all
	./$(EXEC)

all: objs
	${CC} $(OBJS) -o ${EXEC}

objs: $(OBJS)

clean:
	rm -rf *.o $(EXEC)


