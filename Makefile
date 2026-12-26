TARGET      := 3ds-stream
BUILD       := build
SOURCES     := source
DATA        :=
INCLUDES    :=

ARCH        := -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft
CFLAGS      := -g -Wall -O2 -mword-relocations -ffunction-sections \
               $(ARCH) $(INCLUDE) -D__3DS__
CXXFLAGS    := $(CFLAGS) -fno-rtti -fno-exceptions
ASFLAGS     := -g $(ARCH)
LDFLAGS     := -specs=3dsx.specs -g $(ARCH) -Wl,-Map,$(notdir $*.map) \
               -Wl,--gc-sections

LIBS        := -lctru
LIBDIRS     :=

.PHONY: all clean

all: $(TARGET).3dsx

include $(DEVKITPRO)/devkitARM/3ds_rules
