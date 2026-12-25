CFILES = $(shell cat allegro.files) $(wildcard dumb/src/core/*.c dumb/src/it/*.c dumb/src/helpers/*.c) src/pmask.c src/sdl_audio.c dumb/src/allegro/alplay.c
CPPFILES = $(wildcard src/*.cc)
INCS = -I. -Iallegro/include -Idumb/include -Iheaders $(SDLINC)
OBJS = $(CFILES:.c=.o) $(CPPFILES:.cc=.o)
open-invaders: $(OBJS)
	$(CXX) $(LDFLAGS) -o $@ $^ $(LIBS) -lm -pthread
%.o: %.c
	$(CC) $(CFLAGS) $(INCS) -std=gnu99 -fgnu89-inline -fcommon -fno-strict-aliasing -DALLEGRO_STATICLINK -DALLEGRO_LIB_BUILD -c $< -o $@
%.o: %.cc config.h $(wildcard headers/*.h headers/*.hpp)
	$(CXX) $(CXXFLAGS) $(INCS) -std=gnu++14 -DALLEGRO_STATICLINK -c $< -o $@
clean:
	rm -f $(OBJS) open-invaders

.PHONY: clean clean-game
clean-game:
	rm -f src/*.o open-invaders
