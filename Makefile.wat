# ============================================================================
# Build TETRIS++ as a real mode application using Open Watcom
# ============================================================================

CC      = wcc
LINK    = wcl
LIBTOOL = wlib
BUILD   = build\dos
TARGET  = tetrispp.exe

GAME_OBJS = $(BUILD)\tetrispp.obj $(BUILD)\fonts.obj $(BUILD)\intro.obj &
            $(BUILD)\pieces.obj $(BUILD)\runtime.obj $(BUILD)\video.obj

CFLAGS     = -bt=dos -za99 -ml -q -s -oxet -I$(%WATCOM)\h

# ============================================================================
# Rules for automatic resolving of dependencies (.AUTODEPEND)
# ============================================================================

{.}.c{$(BUILD)}.obj: .AUTODEPEND
	$(CC) $(CFLAGS) -fo=$@ $[@

# ============================================================================
# The main targets
# ============================================================================

all: dos .SYMBOLIC

dos: $(BUILD) $(TARGET) .SYMBOLIC

$(BUILD):
	@if not exist build mkdir build
	@if not exist $(BUILD) mkdir $(BUILD)

$(TARGET): $(GAME_OBJS)
	$(LINK) -q $(GAME_OBJS) -fe=$@

clean: .SYMBOLIC
	@if exist $(BUILD)\*.obj del /q $(BUILD)\*.obj
	@if exist $(TARGET) del /q $(TARGET)
