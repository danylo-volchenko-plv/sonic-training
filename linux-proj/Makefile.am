bin_PROGRAMS = hello_world
hello_world_SOURCES = src/main.c \
					  src/hello.c \
					  inc/hello.h
hello_world_CPPFLAGS = -I$(top_srcdir)/inc

.PHONY: clean-all
clean-all:
	$(MAKE) uninstall
	$(MAKE) maintainer-clean
