# ==============================================================================
# Makefile
# ==============================================================================

# ------------------------------------------------------------------------------
# Configurations
# ------------------------------------------------------------------------------

TARGET_NAME = slide_puzzle

C_FILES  = main.c
C_FILES += board.c
C_FILES += dice.c
C_FILES += draw.c
C_FILES += puzzle.c
C_FILES += puzzle_ui.c

H_PATHS  = /usr/include/gtk-3.0
H_PATHS += /usr/include/pango-1.0
H_PATHS += /usr/include/glib-2.0
H_PATHS += /usr/lib/x86_64-linux-gnu/glib-2.0/include
H_PATHS += /usr/include/harfbuzz
H_PATHS += /usr/include/freetype2
H_PATHS += /usr/include/libpng16
H_PATHS += /usr/include/libmount
H_PATHS += /usr/include/blkid
H_PATHS += /usr/include/fribidi
H_PATHS += /usr/include/cairo
H_PATHS += /usr/include/pixman-1
H_PATHS += /usr/include/gdk-pixbuf-2.0
H_PATHS += /usr/include/x86_64-linux-gnu
H_PATHS += /usr/include/gio-unix-2.0
H_PATHS += /usr/include/atk-1.0
H_PATHS += /usr/include/at-spi2-atk/2.0
H_PATHS += /usr/include/at-spi-2.0
H_PATHS += /usr/include/dbus-1.0
H_PATHS += /usr/lib/x86_64-linux-gnu/dbus-1.0/include

LIB_PATHS  = -pthread
LIB_PATHS += -lgtk-3
LIB_PATHS += -lgdk-3
LIB_PATHS += -lz
LIB_PATHS += -lpangocairo-1.0
LIB_PATHS += -lpango-1.0
LIB_PATHS += -lharfbuzz
LIB_PATHS += -latk-1.0
LIB_PATHS += -lcairo-gobject
LIB_PATHS += -lcairo
LIB_PATHS += -lgdk_pixbuf-2.0
LIB_PATHS += -lgio-2.0
LIB_PATHS += -lgobject-2.0
LIB_PATHS += -lglib-2.0


# ------------------------------------------------------------------------------
# Parameters
# ------------------------------------------------------------------------------

# Directories
src_dir = src
obj_dir = obj
output_dir = bin

# Temporary files
obj_files  = $(patsubst %,$(obj_dir)/%,$(C_FILES:%.c=%.o))
dep_files = $(obj_files:%.o=%.d)

# Output file
output_tgt = $(output_dir)/$(TARGET_NAME)

# Search paths
vpath
vpath %.h $(src_dir)
vpath %.c $(src_dir)
vpath %.o $(obj_dir)
vpath %.d $(obj_dir)
vpath % $(output_dir)

# Tools
CROSS   =
CC      = $(CROSS)gcc
CPP     = $(CROSS)gcc -E
LD      = $(CROSS)gcc
NM      = $(CROSS)nm
OBJCOPY = $(CROSS)objcopy
OBJDUMP = $(CROSS)objdump
ECHO    = echo
DATE    = date
TIME    = time
RM      = rm
ECHO_SEPARATE = echo

# Options
proc_flags = -pipe
opt_flags = -g -Os
std_flags = -std=c11

warn_flags = -Wall -Wformat -Wvla
#warn_flags += -Wextra -Wunused -Wpedantic -Wconversion
warn_flags += -fdiagnostics-color=auto

inc_flags = $(patsubst %,-I%,$(H_PATHS))
dep_flags = -MMD -MP

common_flags = $(proc_flags) $(opt_flags) $(std_flags) $(warn_flags)
cc_flags = $(common_flags) $(inc_flags) $(dep_flags)
ld_flags = $(common_flags) $(LIB_PATHS)


# ------------------------------------------------------------------------------
# Commands
# ------------------------------------------------------------------------------

# Default target
.PHONY: all
all: build

# Rebuild execute file
.PHONY: rebuild
rebuild: clean build

# Build and run execute file
.PHONY: build_run
build_run: build run

# Build execute file
.PHONY: build
build: makedirs $(output_tgt)

# Create directories
.PHONY: makedirs
makedirs:
	@if [ ! -d $(obj_dir) ]; then \
		mkdir -pv $(obj_dir); \
	fi
	@if [ ! -d $(output_dir) ]; then \
		mkdir -pv $(output_dir); \
	fi

# Compile
$(obj_dir)/%.o : %.c
	@$(ECHO) --- Compiling $@
	$(CC) -c $(cc_flags) $< -o $@
	@$(ECHO_SEPARATE)

# Link
$(output_tgt): $(obj_files)
	@$(ECHO) --- Linking
	$(LD) $(obj_files) -o $@ $(ld_flags)

# Run execute file
.PHONY: run
run:
	@./$(output_tgt)

# Delete all object files
.PHONY: clean
clean:
	-$(RM) -rf $(obj_dir)/*

# Makefile debug
.PHONY: mk_debug
mk_debug:
	@$(ECHO) obj_files = $(obj_files)
	@$(ECHO) dep_files = $(dep_files)
	@$(ECHO_SEPARATE)
	@$(ECHO) cc_flags = $(cc_flags)
	@$(ECHO_SEPARATE)
	@$(ECHO) ld_flags = $(ld_flags)

# Include dependency
-include $(dep_files)
