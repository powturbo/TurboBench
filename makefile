# powturbo  (c) Copyright 2013-2026
# ----------- Downloading + Compiling -----------------------
# git clone --recursive git://github.com/powturbo/TurboBench.git
# make
#
#----------------
# Cross compile: export CROSS to aarch64 riscv64 loongarch64 or powerpc64le. Ex.:
# export CROSS=aarch64
# Testing with qemu
# qemu-aarch64 -L /usr/aarch64-linux-gnu ./turbobench -l2
# qemu-riscv64 -L /usr/riscv64-linux-gnu ./turbobench -l2
# qemu-ppc64le -L /usr/powerpc64le-linux-gnu
PHAZ ?=0
OPENMP ?= 1 

CC ?= gcc
CXL ?= $(CXX)   # linker
CG ?= clang    # clang faster
CCO ?= $(CC)   # openmp compiler
ifeq ($(STATIC),1)
CCO := gcc
CXL := g++
endif

MAKE    ?= make
CMAKE   ?= cmake
NM      ?= nm
OBJCOPY ?= objcopy

BUILD ?= build
obj = $(addprefix $(BUILD)/,$(patsubst %.c,%.o,$(patsubst %.cc,%.o,$(patsubst %.cpp,%.o,$(patsubst %.s,%.o,$(patsubst %.S,%.o,$(1)))))))

#DEBUG=-DDEBUG -g
DEBUG=-DNDEBUG
JAVA_HOME ?= /usr/lib/jvm/java-8-openjdk-amd64
PREFIX ?= /usr/local
DIRBIN ?= $(PREFIX)/bin
DIRINC ?= $(PREFIX)/include
DIRLIB ?= $(PREFIX)/lib
SRC ?= lib/

#------- OS/ARCH -------------------
ifneq (,$(filter Windows%,$(OS)))
  OS := Windows
  CC=gcc
  CXX=g++
  CXL=g++
  CCO=gcc
  ARCH=x86_64
else
  OS := $(shell uname -s)
  ARCH := $(shell uname -m)
endif

ifndef CROSS
else
  ifeq ($(OS), Windows)
    CP=$(CROSS)-unknown-elf
  else
    CP=$(CROSS)-linux-gnu
  endif

  ifeq ($(CG),clang)
    CG=clang --target=$(CP) --sysroot=/usr/$(CP) -fuse-ld=lld
    CXX:=$(CP)-clang++
    ifeq ($(CC),clang)
      CC=$(CG)
    else
      CC:=$(CP)-gcc
      CXX:=$(CP)-g++
    endif
  else
    CC:=$(CP)-gcc
    CG=$(CC)
    CXX:=$(CP)-g++
  endif
  CXL:=$(CP)-$(CXL)
  CCO:=$(CP)-$(CCO)
#  CROSS:=$(CC)
endif
CHOST=$(CROSS)

ifneq (,$(or $(findstring aarch64,$(CC) $(ARCH)),$(findstring arm64,$(CC) $(ARCH))))
  ARCH = aarch64
else ifneq (,$(findstring riscv64,$(CC) $(ARCH)))
  ARCH = riscv64
else ifneq (,$(findstring iPhone,$(ARCH)))
  ARCH = aarch64
  CFLAGS=-DHAVE_MALLOC_MALLOC
else ifneq (,$(findstring powerpc64le,$(CC) $(ARCH)))
  ARCH = ppc64le
else ifneq (,$(findstring loongarch64,$(CC) $(ARCH)))
  ARCH = loongarch64
else ifneq (,$(findstring x86_64,$(CC) $(ARCH)))
  ARCH = x86_64
endif

ifeq ($(ARCH),aarch64)
  _SSE=-march=armv8-a
  CFLAGS=$(_SSE)
else ifeq ($(ARCH),riscv64)
#  CFLAGS=-march=rv64gc_zba_zbb_zbs
#  CFLAGS=-mabi=lp64d -mno-strict-align
  CFLAGS=-march=rv64gc -mabi=lp64d -fno-tree-vectorize  
  CXXFLAGS=-march=rv64gc -mabi=lp64d -fno-tree-vectorize  
#  MARCH=rv64gc  
#  CFLAGS=$(MARCH)  
#-fno-tree-loop-vectorize
  _SSE=-march=rv64gcv_zvbb
else ifeq ($(ARCH),ppc64le)
  _SSE=-D__SSE4_1__
  CFLAGS=-mcpu=power9 -mtune=power9 $(_SSE)
  CHOST=powerpc64le
else ifeq ($(ARCH),loongarch64)
  _SSE=-mlsx
  CFLAGS=$(_SSE)
else ifeq ($(ARCH),x86_64)
  _SSE=-mavx -mpopcnt
  _AVX2=-march=haswell
endif

ifeq ($(OS),Windows)
  LDFLAGS=-Wl,--stack,33554432 -lpowrprof -Wl,--allow-multiple-definition
endif

CFLAGS+=-w -Wall $(DDEBUG) -fpermissive 
#-Wimplicit-function-declaration -std=gnu99 
CXXFLAGS+=$(DDEBUG) -w -Wall -fpermissive -fno-rtti 

ifeq ($(OS),$(filter $(OS),Linux GNU/kFreeBSD GNU OpenBSD FreeBSD DragonFly NetBSD MSYS_NT Haiku))
LDFLAGS+=-lrt -lpthread
endif

ifdef STATIC
LDFLAGS+=-static
NMEMSIZE=1
endif

ifdef NMEMSIZE
CFLAGS+=-DNMEMSIZE
else ifeq ($(OS),$(filter $(OS),Darwin FreeBSD GNU/kFreeBSD Linux NetBSD SunOS))
LDFLAGS += -ldl
endif

# ---------- OpenMP detection ----------
HAVE_OPENMP := 0
ifneq ($(OPENMP),0) 
  ifeq ($(OS),Darwin)
    LIBOMP_PREFIX := $(shell brew --prefix libomp 2>/dev/null)
    ifneq ($(LIBOMP_PREFIX),)
      OMP_CFLAGS  := -Xpreprocessor -fopenmp -I$(LIBOMP_PREFIX)/include
      OMP_LDFLAGS := -L$(LIBOMP_PREFIX)/lib -lomp
      ifneq ($(shell echo 'int main(){return 0;}' | $(CC) $(OMP_CFLAGS) $(OMP_LDFLAGS) -x c - -o /dev/null 2>/dev/null && echo ok),)
        HAVE_OPENMP := 1
      endif
    endif
  else ifneq (,$(filter MINGW% MSYS% UCRT% CLANG%,$(MSYSTEM)))
    OMP_CFLAGS  := -fopenmp
    OMP_LDFLAGS := -fopenmp
    HAVE_OPENMP := $(shell \
      echo '#include <omp.h>' > _omp_test.c && \
      echo 'int main(){return omp_get_max_threads();}' >> _omp_test.c && \
      $(CG) $(OMP_CFLAGS) _omp_test.c -o _omp_test $(OMP_LDFLAGS) 2>/dev/null && \
      echo 1 || echo 0; \
      rm -f _omp_test.c _omp_test _omp_test.exe)  
  else
    # Linux
    OMP_CFLAGS  := -fopenmp     
    OMP_LDFLAGS := -fopenmp
    HAVE_OPENMP := $(shell echo 'int main(){return 0;}' | $(CCO) $(OMP_CFLAGS) -x c - -o /dev/null 2>/dev/null && echo 1 || echo 0)
  endif
endif

ifeq ($(HAVE_OPENMP),0)
  $(warning OpenMP not available)
  OMP_CFLAGS  :=
  OMP_LDFLAGS :=
else
  $(info OpenMP enabled with $(OMP_CFLAGS) and $(OMP_LDFLAGS))
  LDFLAGS += $(OMP_LDFLAGS)
endif
$(info CC="$(CC)" CXX="$(CXX)"  CXL="$(CXL)"  CG="$(CG)" CCO="$(CCO)" )

all: turbobench 
 
# ***************************************************************** codecs *****************************************************************************
#--- A ------------------------------------------------------------------------------------------------------------------------------------
# aceapex: the library is one translation unit (src/aceapex_api.cpp includes the codec sources); zstd from the zstd submodule
ifneq ($(wildcard aceapex/.),)
PLG_FLAGS += -D_ACEAPEX
ACEAPEX_DIR := aceapex/src
ifeq ($(ARCH),x86_64)
ACEAPEX_FLAGS := $(_AVX2)
else ifeq ($(ARCH),riscv64)
ACEAPEX_FLAGS := $(CFLAGS)
else
ACEAPEX_FLAGS := $(_SSE)
endif
$(BUILD)/$(ACEAPEX_DIR)/aceapex_api.o: $(ACEAPEX_DIR)/aceapex_api.cpp $(wildcard $(ACEAPEX_DIR)/*.cpp) $(wildcard $(ACEAPEX_DIR)/*.h) 
	@mkdir -p $(dir $@)
	$(CXX) -O3 -std=c++17 $(ACEAPEX_FLAGS) -DXXH_INLINE_ALL -Izstd/lib -I$(ACEAPEX_DIR) -c $< -o $@
OB += $(BUILD)/$(ACEAPEX_DIR)/aceapex_api.o
endif

ifneq ($(if $(wildcard aocl-compression/.),$(if $(filter 0,$(AOCL)),,1)),)
ifeq ($(ARCH),x86_64)
PLG_FLAGS += -D_AOCL
AOCL_DIR := aocl-compression
AOCL_SRCS := $(wildcard $(AOCL_DIR)/algo/*/*.*) $(wildcard $(AOCL_DIR)/api/*/*.*) $(AOCL_DIR)/CMakeLists.txt
AOCL_BDIR = $(BUILD)/$(AOCL_DIR)
AOCL_LIB  = $(AOCL_BDIR)/libaocl.a
ifeq ($(OS), Windows)
AOCL_ALIB = $(AOCL_BDIR)/lib/aocl_compression.a
$(AOCL_ALIB): $(AOCL_SRCS)
	@mkdir -p $(dir $@)
	$(MAKE) -C $(AOCL_DIR) BUILD_STATIC_LIBS=1 BUILD_DIR=$(abspath $(AOCL_BDIR)) LIB_DIR=$(abspath $(AOCL_BDIR))/lib
else
ifneq ($(HAVE_OPENMP),0)
  AOCL_OMP = -DAOCL_ENABLE_THREADS=1 -DCMAKE_C_COMPILER=gcc -DCMAKE_CXX_COMPILER=g++ -D$(OMP_CFLAGS)       #-DOpenMP_CXX_FLAGS="-fopenmp" -DOpenMP_CXX_LIB_NAMES="omp" -DOpenMP_omp_LIBRARY=/usr/lib/llvm-*/lib/libomp.so 
endif
AOCL_ALIB = $(AOCL_BDIR)/lib/libaocl_compression.a
$(AOCL_ALIB): $(AOCL_SRCS)
	$(CMAKE) -S $(AOCL_DIR) -B $(AOCL_BDIR) -DCMAKE_INSTALL_PREFIX=$(AOCL_BDIR) -DCMAKE_BUILD_TYPE=Release -DBUILD_STATIC_LIBS=1
	$(CMAKE) --build $(AOCL_BDIR) --target install -j
	@test -f $@ || (echo "ERROR: $@ was not produced by the install step"; exit 1)
endif
$(AOCL_LIB): $(AOCL_ALIB)
	mkdir -p $(dir $@)
	$(NM) -g --defined-only $< | awk '{print $$NF}' | grep -v ':$$' | grep -v '^aocl_llc_' | grep -v '^$$' | LC_ALL=C sort -u | awk 'NF{print $$1" AOCLLZB_"$$1}' > $@.redef
	$(OBJCOPY) --remove-section=".gnu.lto_*" --remove-section=".llvmcmd" --remove-section=".llvmbc" --redefine-syms=$@.redef $< $@
	rm -f $@.redef
	@test -f $@ || (echo "ERROR: failed to create $@"; exit 1)
LIBS += $(AOCL_LIB)
endif
endif

ifneq ($(if $(wildcard axz/.),$(if $(filter 0,$(AXZ)),,1)),)
ifneq ($(OS), Darwin) 
ifneq ($(ARCH),aarch64)
ifneq ($(ARCH),riscv64)
PLG_FLAGS += -D_AXZ 
AXZ_SRCS := $(wildcard axz/c/src/*.[ch])
AXZ_LIB = $(BUILD)/axz/libaxz.a
$(AXZ_LIB): $(AXZ_SRCS)
	$(CMAKE) -S axz -B $(BUILD)/axz -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS="-Wno-implicit-function-declaration" -DAXZ_BUILD_TESTS=OFF -DAXZ_BUILD_BENCH=OFF -DAXZ_BUILD_EXAMPLES=OFF -DAXZ_BUILD_CLI=OFF && cmake --build $(BUILD)/axz --config Release
LIBS += $(AXZ_LIB)
endif
endif
endif
endif

#--- B -------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard turbobench_/bcm/.),$(if $(filter 0,$(BCM)),,1)),)
PLG_FLAGS+=-D_BCM
OB+=$(call obj,turbobench_/bcm/bcm.o)
endif

ifneq ($(if $(wildcard blaris/.),$(if $(filter 0,$(BLARIS)),,1)),)
PLG_FLAGS+=-D_BLARIS
BLARIS_LEVELS := 1 2 3 4 5 6 7 8 9
BLARIS_OBJS := $(foreach L,$(BLARIS_LEVELS),$(BUILD)/turbobench_/blaris/blaris_l$(L).o)
$(BUILD)/turbobench_/blaris/blaris_l%.o: turbobench_/blaris/blaris_tb.c $(wildcard blaris/include/*.h blaris/src/*.c)
	@mkdir -p $(dir $@)
	$(CC) -O3 -DNDEBUG -Iblaris/include -Iblaris/src -DBLARIS_TB_LEVEL=$* -c $< -o $@
OB += $(BLARIS_OBJS)
endif

ifneq ($(if $(wildcard Blaze0/.),$(if $(filter 0,$(BLAZE)),,1)),)
PLG_FLAGS+=-D_BLAZE
endif

ifneq ($(if $(wildcard brotli/.),$(if $(filter 0,$(BROTLI)),,1)),)
PLG_FLAGS+=-D_BROTLI -Ibrotli/c/include
BROTLI_SRCS := $(wildcard brotli/c/common/*.c) $(wildcard brotli/c/dec/*.c) $(wildcard brotli/*.c) $(wildcard brotli/c/enc/*.c)
ifdef CROSS
BROTLI_CC=-DCMAKE_C_COMPILER=$(CC)
endif
BROTLI_LIB := $(BUILD)/brotli/libbrotlienc.a $(BUILD)/brotli/libbrotlidec.a $(BUILD)/brotli/libbrotlicommon.a
$(BROTLI_LIB): $(BROTLI_SRCS)
	$(CMAKE) -S brotli -B $(BUILD)/brotli -DBUILD_SHARED_LIBS=OFF -DBROTLI_BUILD_TOOLS=OFF -DBROTLI_BUNDLED_MODE=ON $(BROTLI_CC) 
	$(CMAKE) --build $(BUILD)/brotli --parallel 4
LIBS+=$(BROTLI_LIB)
endif

ifneq ($(if $(wildcard bz2-ng/.),$(if $(filter 0,$(BZ2_NG)),,1)),)
ifneq ($(OS), Darwin) 
ifneq ($(OS), Windows) #rename w. objcopy not working
PLG_FLAGS += -D_BZ2_NG
BZ2_NG_SRCS := $(wildcard bz2-ng/c/lib/*.c)
BZ2_NG_ALIB  = $(BUILD)/bz2-ng/libbz2.a          
BZ2_NG_LIB   = $(BUILD)/bz2-ng/libbz2_ng.a
$(BZ2_NG_ALIB): $(BZ2_NG_SRCS)
	$(CMAKE) -S bz2-ng/c -B $(BUILD)/bz2-ng -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_COMPILER=gcc -DWIN32=1 -DBZ2NG_BUILD_PROGRAMS=OFF  -DBZ2NG_BUILD_SHARED=OFF -DBZ2NG_BUILD_TESTS=OFF -DBZ2NG_BUILD_BENCH=OFF
	$(CMAKE) --build $(BUILD)/bz2-ng --config Release 
ifeq ($(OS),Darwin)
#  OBJCOPY ?= $(shell which llvm-objcopy || which gobjcopy || echo objcopy)
  OBJCOPY = llvm-objcopy
else
  OBJCOPY ?= objcopy
endif
$(BZ2_NG_LIB): $(BZ2_NG_ALIB)
	mkdir -p $(dir $@)
	$(NM) -g --defined-only $< | awk '{print $$NF}' | grep -v ':$$' | grep -v '^bz2_ng_' | grep -v '^$$' | LC_ALL=C sort -u | awk 'NF{print $$1" bz2_ng_"$$1}' > $@.redef
	$(OBJCOPY) --remove-section=".gnu.lto_*" --remove-section=".llvmcmd" --remove-section=".llvmbc" --redefine-syms=$@.redef $< $@
	rm -f $@.redef
	@test -f $@ || (echo "ERROR: failed to create $@"; exit 1)
LIBS += $(BZ2_NG_LIB)
endif
endif
endif

ifneq ($(if $(wildcard bzip2/.),$(if $(filter 0,$(BZIP2)),,1)),)
PLG_FLAGS+=-D_BZIP2
BZIP2_OBJS = $(call obj,bzip2/blocksort.o bzip2/huffman.o bzip2/crctable.o bzip2/randtable.o bzip2/compress.o bzip2/decompress.o bzip2/bzlib.o)
BZIP2_LIB = $(BUILD)/bzip2/libbzip2.a
$(BZIP2_LIB): $(BZIP2_OBJS) | $(BUILD)/bzip2
	$(AR) rcs $@ $^
LIBS += $(BZIP2_LIB)
endif

ifneq ($(if $(wildcard bzip3/.),$(if $(filter 0,$(BZIP3)),,1)),)
PLG_FLAGS+=-D_BZIP3
BZIP3_SRCS := bzip3/src/libbz3.c $(wildcard bzip3/src/coder/*.c) bzip3/src/sys/crc.c
#$(wildcard bzip3/src/sys/*.c)
ifeq ($(ARCH),x86_64)
BZIP3_SRCS += bzip3/src/sys/crcx86.c
#else ifeq ($(ARCH),aarch64)
#BZIP3_SRCS += bzip3/src/sys/crcarm.c
endif
BZIP3_OBJS := $(call obj,$(BZIP3_SRCS))
$(BZIP3_OBJS): $(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(_SSE) -Ibzip3/include -Ibzip3/src -Ibzip3/3rdparty/libsais -c $< -o $@
OB += $(BZIP3_OBJS)
endif

#--- C ----------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard c-blosc2//.),$(if $(filter 0,$(BLOSC)),,1)),)
ifneq ($(OS), Windows)  # not compiling for windows in CI. ar.exe ERROR
C_BLOSC2_SRCS := $(wildcard c-blosc2/blosc/*.*) $(wildcard c-blosc2/blosc/win32/*.*) $(wildcard c-blosc2/include/*.*) $(wildcard c-blosc2/include/blosc2/*.*) $(wildcard c-blosc2/plugins/codecs/*/*.*) \
                 $(wildcard c-blosc2/plugins/filters/*/*.*) $(wildcard c-blosc2/plugins/tuners/*.*) 
ifdef CROSS #ERROR IN C_BLOSC BUILD  
ifeq ($(ARCH), riscv64) 
BLOSC_CC := -DCMAKE_C_FLAGS="" 
endif
BLOSC_CC += -DCMAKE_C_COMPILER=$(CC) 
BLOSC_EXP = export CMAKE_OSX_ARCHITECTURES=$(CROSS) &&
else
PLG_FLAGS+=-D_BLOSC
C_BLOSC2_LIB = $(BUILD)/c-blosc2/blosc/libblosc2.a
$(C_BLOSC2_LIB): $(C_BLOSC2_SRCS)
	$(BLOSC_EXP) $(CMAKE) -S c-blosc2 -B $(BUILD)/c-blosc2 -DBLOSC_ZSTD_SOURCE_DIR=zstd -DBUILD_TESTS=OFF -DBUILD_BENCHMARKS=OFF -DBUILD_EXAMPLES=OFF -DBUILD_FUZZERS=OFF \
	          -DPREFER_EXTERNAL_LZ4=ON -DPREFER_EXTERNAL_ZLIB=ON -DPREFER_EXTERNAL_ZSTD=ON  -DBUILD_SHARED=OFF -DBUILD_SHARED_LIBS=OFF $(BLOSC_CC)
	$(CMAKE) --build $(BUILD)/c-blosc2 --parallel 1
endif
LIBS += $(C_BLOSC2_LIB)
endif
endif

ifneq ($(wildcard ClickhouseXXX/.),)
PLG_FLAGS+=-D_CLICKHOUSE -IClickhouse/src -IClickhouse	#-IClickhouse/base/pcg_random -IContrib/abseil-cpp
OB+=$(call obj,Clickhouse/src/Compression/LZ4_decompress_faster.o)
endif

ifneq ($(wildcard Clickhouse/src/IO/LZMA/.),)
LZMAC_DIR := Clickhouse/src/IO/LZMA
PLG_FLAGS += -D_LZMACH
LZMAC_SRCS := $(wildcard $(LZMAC_DIR)/*.cpp)
LZMAC_OBJS := $(patsubst $(LZMAC_DIR)/%.cpp,$(BUILD)/LZMAC/%.o,$(LZMAC_SRCS))
$(BUILD)/LZMAC/%.o: $(LZMAC_DIR)/%.cpp
	@mkdir -p $(dir $@)
	$(CXL) -O3 -std=c++20 -IClickhouse/src -IClickhouse/src/LZMA -IClickhouse -c $< -o $@
LZMAC_LIB := $(BUILD)/LZMAC/liblzmac.a
$(LZMAC_LIB): $(LZMAC_OBJS)
	@mkdir -p $(dir $@)
	$(AR) rcs $@ $^
LIBS += $(LZMAC_LIB)
endif

ifneq ($(if $(wildcard ClickHouse0/.),$(if $(filter 0,$(CLIKHOUSE)),,1)),)
PLG_FLAGS += -D_CH -IClickHouse/base 
#-IClickHouse/base/pcg-random
CH_SRCS := $(wildcard ClickHouse/src/Compression/MinLZ*.cpp) $(wildcard ClickHouse/src/Compression/LZ4_*.cpp) 
#ClickHouse/src/Compression/CompressionCodecT64.cpp 
#$(wildcard ClickHouse/src/Compression/PcoDecoder.cpp)
#$(wildcard ClickHouse/src/IO/LZMA/*.cpp) 
CH_OBJS := $(call obj,$(CH_SRCS))
$(CH_OBJS): $(BUILD)/%.o: %.cpp | $(BUILD)
	@mkdir -p $(dir $@)
	$(CXL) -O3 $(_AVX2) -w -fstrict-aliasing -falign-loops=32 -fomit-frame-pointer -IClickHouse/src -IClickHouse/base -IClickHouse/base/pcg-random  -std=c++23 -c $< -o $@
CH_LIB = $(BUILD)/ClickHouse/libCH.a
$(CH_LIB): $(CH_OBJS) | $(BUILD)/ClickHouse
	$(AR) rcs $@ $^
LIBS += $(CH_LIB)
endif

#--- F ----------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard firetrail/.),$(if $(filter 0,$(FIRETRAIL)),,1)),)
ifneq ($(OS), Windows)
ifneq ($(OS), Darwin)
ifneq ($(ARCH), riscv64)
PLG_FLAGS+=-D_FIRETRAIL -I$(BUILD)/firetrail/include
FIRETRAIL_SRCS := $(wildcard firetrail/src/algorihms/*.zig) $(wildcard firetrail/src/*.zig) $(wildcard firetrail/*.zig)   
FIRETRAIL_LIB  := $(BUILD)/firetrail/lib/libfiretrail.a
$(FIRETRAIL_LIB): $(FIRETRAIL_SRCS)
	@mkdir -p $(dir $(FIRETRAIL_LIB))
	cd firetrail && zig build --release=fast -p $(abspath $(BUILD)/firetrail)
LIBS += $(FIRETRAIL_LIB)
endif
endif
endif
endif

#--- G -----------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard GLZA/.),$(if $(filter 0,$(GLZA)),,1)),)
PLG_FLAGS+=-D_GLZA
GLZA_OBJS := $(call obj,GLZA/GLZAmodel.o GLZA/GLZAcomp.o GLZA/GLZAencode.o GLZA/GLZAcompress.o GLZA/GLZAformat.o GLZA/GLZAdecode.o)
$(GLZA_DIR)/%.o: GLZA/%.c
	 $(CC) -O2 $(CFLAGS) $< -c -o $@
OB += $(GLZA_OBJS)
endif

#--- H -----------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard heatshrink/.),$(if $(filter 0,$(HEATSHRINK)),,1)),)
PLG_FLAGS+=-D_HEATSHRINK
HEATSHRINK_SRCS := heatshrink/heatshrink_encoder.c heatshrink/heatshrink_decoder.c turbobench_/heatshrink/heatshrink.c
HEATSHRINK_OBJS := $(call obj,$(HEATSHRINK_SRCS))
$(HEATSHRINK_OBJS): $(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -O3 -DNDEBUG -Wno-int-conversion -fstack-usage -c $< -o $@
OB += $(HEATSHRINK_OBJS)
endif

#--- I -----------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard iguana/.),$(if $(filter 0,$(IGUANA)),,1)),)
ifneq ($(filter $(ARCH),aarch64 x86_64),)
ifneq ($(OS),Windows)
PLG_FLAGS += -D_IGUANA
IGUANA_DIR := iguana/iguana
IGUANA_BD := $(BUILD)/iguana
IGUANA_CC := $(CG)
ifeq ($(OS),Windows)
IGUANA_CC := clang
endif
IGUANA_FLAGS := -std=c++20 -DIGUANA_STATIC -fno-math-errno -DIGUANA_COMPILER_GNU=$(IGUANA_CC)
#-DIGUANA_EXPORTS=1 
ifeq ($(IGUANA_CC),clang)
IGUANA_FLAGS += -DIGUANA_COMPILER_CLANG
endif

OBJS_CX := $(IGUANA_BD)/ans1.o $(IGUANA_BD)/ans32.o $(IGUANA_BD)/ans_bitstream.o $(IGUANA_BD)/ans_byte_statistics.o $(IGUANA_BD)/ans_nibble.o $(IGUANA_BD)/ans_nibble_statistics.o\
           $(IGUANA_BD)/common.o $(IGUANA_BD)/decoder.o $(IGUANA_BD)/encoder.o $(IGUANA_BD)/entropy.o $(IGUANA_BD)/error.o $(IGUANA_BD)/output_stream.o
ifeq ($(ARCH),aarch64)
OBJS_CX += $(IGUANA_BD)/ans32_neon.o $(IGUANA_BD)/decoder_neon.o
endif

$(IGUANA_BD)/ans1.o:                 $(IGUANA_DIR)/ans1.cpp
$(IGUANA_BD)/ans32.o:                $(IGUANA_DIR)/ans32.cpp
$(IGUANA_BD)/ans_bitstream.o:        $(IGUANA_DIR)/ans_bitstream.cpp
$(IGUANA_BD)/ans_byte_statistics.o:  $(IGUANA_DIR)/ans_byte_statistics.cpp
$(IGUANA_BD)/ans_nibble.o:           $(IGUANA_DIR)/ans_nibble.cpp
$(IGUANA_BD)/ans_nibble_statistics.o:$(IGUANA_DIR)/ans_nibble_statistics.cpp
$(IGUANA_BD)/common.o:               $(IGUANA_DIR)/common.cpp
$(IGUANA_BD)/decoder.o:              $(IGUANA_DIR)/decoder.cpp
$(IGUANA_BD)/encoder.o:              $(IGUANA_DIR)/encoder.cpp
$(IGUANA_BD)/entropy.o:              $(IGUANA_DIR)/entropy.cpp
$(IGUANA_BD)/error.o:                $(IGUANA_DIR)/error.cpp
$(IGUANA_BD)/output_stream.o:        $(IGUANA_DIR)/output_stream.cpp
$(IGUANA_BD)/ans32_neon.o:           $(IGUANA_DIR)/ans32_neon.cpp
$(IGUANA_BD)/decoder_neon.o:         $(IGUANA_DIR)/decoder_neon.cpp
$(OBJS_CX): | $(IGUANA_BD)/iguana
	$(IGUANA_CC) -O3 $(CFLAGS) $(IGUANA_FLAGS) $(_SSE) -c $< -o $@

ifeq ($(ARCH),x86_64)
OBJS_CX512 := $(IGUANA_BD)/ans32_avx512.o
$(IGUANA_BD)/ans32_avx512.o: $(IGUANA_DIR)/ans32_avx512.cpp
$(OBJS_CX512): | $(IGUANA_BD)/iguana
	$(IGUANA_CC) -O3 $(CFLAGS) $(IGUANA_FLAGS) -mavx512vl -mavx512bw -c $< -o $@
endif

$(IGUANA_BD)/iguana:
	mkdir -p $@
IGUANA_LIB  := $(IGUANA_BD)/libiguana.a
$(IGUANA_LIB): $(OBJS_CX) $(OBJS_CX512) | $(IGUANA_BD)/iguana
	$(AR) rcs $@ $^
LIBS += $(IGUANA_LIB)
endif 
endif 
endif

ifneq ($(if $(wildcard isa-l/.),$(if $(filter 0,$(ISA_L)),,1)),)
  ifndef CROSS
    NASM := $(shell command -v nasm 2>/dev/null)
    ifeq ($(NASM),)
      ifneq ($(wildcard isa-l_/$(OS)-$(ARCH)/isa-l.a),)
        $(info --> nasm not installed, using precompiled libs)
        PLG_FLAGS += -D_ISA_L
        ISAL_LIB := isa-l_/$(OS)-$(ARCH)/isa-l.a
      else
        $(info --> nasm not installed and no precompiled lib: isa-l_/$(OS)-$(ARCH)/isa-l.a)
      endif
    else
      PLG_FLAGS += -D_ISA_L
      ifeq ($(OS), Windows) 
        CMAKE_FLAGS := arch=mingw AR=ar 
      endif
      ISAL_SRCS := $(wildcard isa-l/igzip/*.*) $(wildcard isa-l/igzip/aarch64/*.*) $(wildcard isa-l/igzip/riscv64/*.*) $(wildcard isa-l/shim/*.*) $(wildcard isa-l/include/*.*)
      ISAL_LIB  := $(BUILD)/isa-l/isa-l.a
      $(ISAL_LIB): $(ISAL_SRCS)
	@echo "--> nasm installed, building isa-l"
	@mkdir -p  $(BUILD)/isa-l 
	$(MAKE) -C isa-l -f Makefile.unx units=igzip $(CMAKE_FLAGS)
	@mv -f isa-l/bin/isa-l.a $(ISAL_LIB)
    endif
    LIBS += $(ISAL_LIB)
  endif
endif

#--- K ---------------------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard kanzi-cpp/.),$(if $(filter 0,$(KANZI)),,1)),)
PLG_FLAGS += -D_KANZI 
KANZI_SRCS := $(wildcard kanzi-cpp/src/io/*.cpp) $(wildcard kanzi-cpp/src/entropy/*.cpp) $(wildcard kanzi-cpp/src/bitstream/*.cpp) $(wildcard kanzi-cpp/src/*.cpp) $(wildcard kanzi-cpp/src/transform/*.cpp)
KANZI_LIB = $(BUILD)/kanzi-cpp/libkanzi.a
$(KANZI_LIB): $(KANZI_SRCS)
	$(CMAKE) -S kanzi-cpp -B $(BUILD)/kanzi-cpp -DKANZI_ENABLE_NATIVE_OPTIMIZATIONS=OFF -DCMAKE_CXX_COMPILER="$(CXX)" -DCMAKE_C_COMPILER="$(CC)"
	$(CMAKE) --build $(BUILD)/kanzi-cpp --config Release
LIBS += $(KANZI_LIB)
endif

ifneq ($(if $(wildcard KittenRed/.),$(if $(filter 0,$(KITTENRED)),,1)),)
ifeq ($(ARCH),x86_64)
PLG_FLAGS+=-D_KITTENRED
KITTENRED_FLAGS := $(_SSE)
ifeq ($(ARCH),x86_64)
KITTENRED_FLAGS = $(_AVX2)
endif

KITTENRED_SRCS := $(wildcard KittenRed/lib/src/*.c)
KITTENRED_OBJS := $(call obj,$(KITTENRED_SRCS))
$(KITTENRED_OBJS): $(BUILD)/%.o: %.c | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) -O3 -c $(KITTENRED_FLAGS) -IKittenRed/lib/include $< -o $@
KITTENRED_LIB = $(BUILD)/KittenRed/libkittenred.a
$(KITTENRED_LIB): $(KITTENRED_OBJS) | $(BUILD)/KittenRed
	$(AR) rcs $@ $^
LIBS += $(KITTENRED_LIB)
endif
endif

#---- L ------------------------------------------------------------------------------------------------------------------------
ifneq ($(wildcard lib/.),)
PLG_FLAGS+=-D_LIB
endif

ifneq ($(if $(wildcard libbsc/.),$(if $(filter 0,$(LIBBSC)),,1)),)
PLG_FLAGS+=-D_LIBBSC
ifneq ($(HAVE_OPENMP),0)
  LIBBSC_FLAGS   := -DLIBBSC_OPENMP_SUPPORT -DLIBSAIS_OPENMP $(OMP_CFLAGS)
  LIBSAIS_CFLAGS := -DLIBSAIS_OPENMP $(OMP_CFLAGS) -Wno-deprecated-openmp
endif
OB += $(BUILD)/libbsc/libbsc/libbsc/libbsc.o $(BUILD)/libbsc/libbsc/coder/coder.o $(BUILD)/libbsc/libbsc/coder/qlfc/qlfc.o $(BUILD)/libbsc/libbsc/coder/qlfc/qlfc_model.o $(BUILD)/libbsc/libbsc/filters/detectors.o \
      $(BUILD)/libbsc/libbsc/filters/preprocessing.o $(BUILD)/libbsc/libbsc/adler32/adler32.o $(BUILD)/libbsc/libbsc/bwt/bwt.o $(BUILD)/libbsc/libbsc/st/st.o $(BUILD)/libbsc/libbsc/lzp/lzp.o \
      $(BUILD)/libbsc/libbsc/platform/platform.o 
ifeq ($(ARCH),x86_64)
LIBBSC_FLAGS += $(_AVX2)
endif
$(BUILD)/libbsc/%.o: libbsc/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O3 $(LIBBSC_FLAGS) -DLIBBSC_SORT_TRANSFORM_SUPPORT -ICSC/src/libcsc -c $< -o $@
$(BUILD)/libbsc/%.o: libbsc/%.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(LIBSAIS_CFLAGS) -c $< -o $@
endif

ifneq ($(wildcard libbsc_cmake/.),)
PLG_FLAGS+=-D_LIBBSC
LIBBSC_SRCS := $(BUILD)/libbsc/libbsc/libbsc/libbsc.o $(BUILD)/libbsc/libbsc/coder/coder.o $(BUILD)/libbsc/libbsc/coder/qlfc/qlfc.o $(BUILD)/libbsc/libbsc/coder/qlfc/qlfc_model.o $(BUILD)/libbsc/libbsc/filters/detectors.o \
      $(BUILD)/libbsc/libbsc/filters/preprocessing.o $(BUILD)/libbsc/libbsc/adler32/adler32.o $(BUILD)/libbsc/libbsc/bwt/bwt.o $(BUILD)/libbsc/libbsc/st/st.o $(BUILD)/libbsc/libbsc/lzp/lzp.o \
      $(BUILD)/libbsc/libbsc/platform/platform.o $(BUILD)/libbsc/libbsc/bwt/libsais/libsais.o
LIBBSC_LIB = $(BUILD)/libbsc/libbsc.a
$(LIBBSC_LIB): $(LIBSC_SRCS)
	$(CMAKE) -S libbsc -B $(BUILD)/libbsc -DBSC_ENABLE_CUDA=OFF
	$(CMAKE) --build $(BUILD)/libbsc --config Release
LIBS+=$(LIBBSC_LIB)
endif

ifneq ($(if $(wildcard libdeflate/.),$(if $(filter 0,$(LIBDEFLATE)),,1)),)
PLG_FLAGS+=-D_LIBDEFLATE
LIBDEFLATE_SRCS := $(wildcard libdeflate/lib/*.c) libdeflate/lib/arm/cpu_features.c libdeflate/lib/x86/cpu_features.c 
LIBDEFLATE_LIB = $(BUILD)/libdeflate/libdeflate.a
$(LIBDEFLATE_LIB): $(LIBDEFLATE_SRCS) libdeflate/CMakeLists.txt
	$(CMAKE) -S libdeflate -B $(BUILD)/libdeflate -DLIBDEFLATE_BUILD_SHARED_LIB=OFF -DLIBDEFLATE_BUILD_GZIP=OFF -DCMAKE_C_COMPILER="$(CC)" 
	$(CMAKE) --build $(BUILD)/libdeflate --config Release
LIBS+=$(LIBDEFLATE_LIB)
endif

ifneq ($(if $(wildcard libslz/.),$(if $(filter 0,$(LIBSLZ)),,1)),)
PLG_FLAGS+=-D_LIBSLZ
LIBSLZ_SRCS := libslz/src/slz.c libslz/src/uslz.c libslz/src/slz_common.c
OB+=$(call obj,$(LIBSLZ_SRCS))
endif

ifneq ($(if $(wildcard lizard/.),$(if $(filter 0,$(LIZARD)),,1)),)
LIZARD_SRCS := $(wildcard lizard/lib/*.c) $(wildcard lizard/lib/entropy/*.c) 
LIZARD_SRCS := $(filter-out %/debug.c, $(LIZARD_SRCS))
OB += $(call obj,$(LIZARD_SRCS))
endif

ifneq ($(wildcard ../lz/.),)
PLG_FLAGS+=-D_LZ
LZ_DIR=../lz
LZ_SRCS := $(shell find $(LZ_DIR)/lib -type f -name '*.[c]')
LZ_LIB = $(BUILD)/lz/liblz.a
$(LZ_LIB):  $(LZ_SRCS)
	@mkdir -p $(BUILD)/lz
	$(MAKE) $(LZ_LIB) -C $(LZ_DIR) BUILD=$(BUILD)/lz
LIBS += $(LZ_LIB)
endif
ifneq ($(wildcard ../ic/.),)
PLG_FLAGS+=-D_TURBOPFOR
IC_DIR=../ic
IC_SRCS := $(shell find $(IC_DIR)/lib -type f -name '*.[c]' -name '*.[a]')
IC_LIB = $(BUILD)/ic/libic.a
$(IC_LIB):  $(IC_SRCS)
	@mkdir -p $(BUILD)/ic
	$(MAKE) -C $(IC_DIR) BUILD=$(BUILD)/ic
LIBS += $(IC_LIB)
endif

ifneq ($(if $(wildcard lz0/.),$(if $(filter 0,$(LZ0)),,1)),)
ifneq ($(OS),Darwin)
PLG_FLAGS += -D_LZ0
LZ0_CSRCS := $(wildcard lz0/lz0/*.c) $(wildcard lz0/zx0_compressor/*.c) $(wildcard lz0/zx0_decompressor/*.c)

LZ0_FLAGS := $(CFLAGS)
LZ0_COBJS := $(call obj,$(LZ0_CSRCS))
ifeq ($(ARCH), x86_64)
LZ0_sSRCS = $(wildcard lz0/lz0/lz*$(ARCH).s)
LZ0_SSRCS = $(wildcard lz0/lz0/lz0*$(ARCH).S)
LZ0_FLAGS := $(_AVX2)
else 
  ARCHA := $(ARCH)
  ifeq ($(ARCH),aarch64)
    ARCHA = arm64
    LZ0_FLAGS := $(_SSE)
  endif
  LZ0_SSRCS = $(wildcard lz0/lz0/lz0*$(ARCHA).S)
endif
LZ0_sOBJS := $(call obj,$(LZ0_sSRCS))
LZ0_SOBJS := $(call obj,$(LZ0_SSRCS))
LZ0_s_SKIP := $(LZ0_SOBJS) $(BUILD)/lz0/lz0/lz0dec_fast_x86_64.o
$(LZ0_COBJS): $(BUILD)/%.o: %.c | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) -O3 -DNDEBUG $(LZ0_FLAGS) -c $< -o $@
$(filter-out $(LZ0_s_SKIP),$(LZ0_sOBJS)): $(BUILD)/%.o: %.s | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) -O3 -DNDEBUG $(LZ0_FLAGS) -c $< -o $@
$(LZ0_SOBJS): $(BUILD)/%.o: %.S | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) -O3 -DNDEBUG $(LZ0_FLAGS) -c $< -o $@
LZ0_LIB = $(BUILD)/lz0/liblz0.a
$(LZ0_LIB): $(LZ0_COBJS) $(LZ0_sOBJS) $(LZ0_SOBJS) | $(BUILD)/lz0
	$(AR) rcs $@ $^
LIBS += $(LZ0_LIB)
endif
endif

ifneq ($(if $(wildcard lz4/.),$(if $(filter 0,$(LZ4)),,1)),)
PLG_FLAGS+=-D_LZ4
OB+=$(call obj,lz4/lib/lz4hc.o lz4/lib/lz4.o lz4/lib/lz4frame.o lz4/lib/xxhash.o)
$(BUILD)/lz4/lib/%.o: lz4/lib/%.c
	@mkdir -p $(dir $@)
	$(CC) -O3 -DLZ4F_MULTITHREAD=1 -c $< -o $@
endif

ifneq ($(if $(wildcard lzav/.),$(if $(filter 0,$(LZAV)),,1)),)
PLG_FLAGS+=-D_LZAV
endif

ifneq ($(if $(wildcard lzfse/.),$(if $(filter 0,$(LZFSE)),,1)),)
PLG_FLAGS+=-D_LZFSE
OB+=$(call obj,lzfse/src/lzfse_decode_base.o lzfse/src/lzfse_decode.o lzfse/src/lzfse_encode_base.o lzfse/src/lzfse_encode.o lzfse/src/lzfse_fse.o lzfse/src/lzvn_decode_base.o lzfse/src/lzvn_encode_base.o)
endif

ifneq ($(if $(wildcard lzham_codec_devel/.),$(if $(filter 0,$(LZHAM)),,1)),)
ifneq ($(OS),Darwin)
PLG_FLAGS += -D_LZHAM
LZHAM_FLAGS := -D"UINT64_MAX=-1ull" -Ilzham_codec_devel/include -Ilzham_codec_devel/lzhamcomp -Ilzham_codec_devel/lzhamdecomp -Wno-deprecated-enum-enum-conversion
LZHAM_SRCS := $(wildcard lzham_codec_devel/lzhamcomp/*.cpp) $(wildcard lzham_codec_devel/lzhamdecomp/*.cpp) $(wildcard lzham_codec_devel/lzhamlib/*.cpp)
ifeq ($(OS), Windows)
LZHAM_SRCS := $(filter-out %/lzhamdecomp/lzham_platform.cpp,$(LZHAM_SRCS))
$(BUILD)/lzham_codec_devel/lzhamdecomp/lzham_platform.o: lzham_codec_devel/lzhamdecomp/lzham_platform.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O3 -D_MSC_VER $(LZHAM_FLAGS) -c $< -o $@
OB += $(BUILD)/lzham_codec_devel/lzhamdecomp/lzham_platform.o
else
  LZHAM_SRCS := $(filter-out %/lzham_win32_threading.cpp,$(LZHAM_SRCS))
  LZHAM_FLAGS += -DTHREAD_MODEL_POSIX
endif
LZHAM_OBJS := $(call obj,$(LZHAM_SRCS))
$(LZHAM_OBJS): $(BUILD)/%.o: %.cpp | $(BUILD)
	@mkdir -p $(dir $@)
	$(CXX) -O3 $(LZHAM_FLAGS) -c $< -o $@
LZHAM_LIB = $(BUILD)/lzham_codec_devel/liblzham.a
$(LZHAM_LIB): $(LZHAM_OBJS) | $(BUILD)/lzham_codec_devel
	$(AR) rcs $@ $^
LIBS += $(LZHAM_LIB)
endif
endif

ifneq ($(if $(wildcard lzlib/.),$(if $(filter 0,$(LZLIB)),,1)),)
PLG_FLAGS+=-D_LZLIB
OB+=$(call obj,lzlib/lzlib.o turbobench_/lzlib/bbexample.o)
endif

ifneq ($(if $(wildcard lzma/.),$(if $(filter 0,$(LZMA)),,1)),)
PLG_FLAGS+=-D_LZMA
LZMA_SRCS := lzma/C/Alloc.c lzma/C/CpuArch.c lzma/C/LzFind.c lzma/C/LzmaDec.c lzma/C/LzmaEnc.c lzma/C/LzmaLib.c lzma/C/Threads.c lzma/C/LzFindMt.c lzma/C/LzFindOpt.c
OB += $(call obj,$(LZMA_SRCS))
endif

ifneq ($(if $(wildcard lzo/.),$(if $(filter 0,$(LZO)),,1)),)
PLG_FLAGS+=-D_LZO -Ilzo/include
LZO_SRCS := $(wildcard lzo/src/*.c)
LZO_LIB = $(BUILD)/lzo/liblzo2.a
$(LZO_LIB): $(LZO_SRCS)
	$(CMAKE) -S lzo -B $(BUILD)/lzo -DCMAKE_INSTALL_PREFIX=$(BUILD) -DCMAKE_POLICY_VERSION_MINIMUM=3.5 -DCMAKE_C_COMPILER="$(CC)" 
	$(CMAKE) --build $(BUILD)/lzo --config Release
LIBS += $(LZO_LIB)
endif

ifneq ($(if $(wildcard lzsa/.),$(if $(filter 0,$(LZSA)),,1)),)
ifneq ($(OS),Darwin)
PLG_FLAGS+=-D_LZSA
LZSA_SRCS := $(wildcard lzsa/src/*.c)
LZSA_SRCS := $(filter-out lzsa/src/lzsa.c,$(LZSA_SRCS))
ifneq ($(DIVSORT), 1)
LZSA_SRCS += $(wildcard lzsa/src/libdivsufsort/lib/*.c)
DIVSORT=1
endif
LZSA_OBJS := $(call obj,$(LZSA_SRCS))
$(LZSA_OBJS): $(BUILD)/%.o: %.c | $(BUILD)
	@mkdir -p $(dir $@)
	$(CXX) -O3 -w -fpermissive -Ilzsa/src -Ilzsa/src/libdivsufsort/include -c $< -o $@
OB += $(LZSA_OBJS)
endif
endif

ifneq ($(and $(wildcard LZSSE/.),$(filter x86_64,$(ARCH))),)
PLG_FLAGS += -D_LZSSE
OB += $(addprefix $(BUILD)/LZSSE/, lzsse2/lzsse2.o lzsse4/lzsse4.o lzsse8/lzsse8.o)
$(BUILD)/LZSSE/%.o: LZSSE/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O2 -msse4.1 -std=c++11 $< -c -o $@
endif

ifneq ($(if $(wildcard liblzraven/.),$(if $(filter 0,$(LZRAVEN)),,1)),)
PLG_FLAGS+=-D_LZRAVEN
LZRAVEN_DIR=liblzraven
LZRAVEN_SRCS := $(wildcard liblzraven/src/*.*)
LZRAVEN_LIB = $(BUILD)/liblzraven/liblzraven.a
$(LZRAVEN_LIB):  $(LZRAVEN_SRCS)
	@mkdir -p $(BUILD)/liblzraven 
	$(MAKE) lib -C $(LZRAVEN_DIR) WARN="-Wno-error=format-truncation" CC=$(CC) BUILD=$(abspath $(BUILD)/liblzraven) 
LIBS += $(LZRAVEN_LIB)
endif

#---- M ----------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard memlz/.),$(if $(filter 0,$(MEMLZ)),,1)),)
PLG_FLAGS+=-D_MEMLZ
ifeq ($(ARCH),x86_64)
MEMLZ_FLAGS := $(_SSE)
endif
MEMLZ_LIB := $(BUILD)/memlz/memlz.o
$(BUILD)/memlz/memlz.c: memlz/memlz.h
	@mkdir -p $(dir $@)
	cp memlz/memlz.h $(BUILD)/memlz/memlz.c 
$(MEMLZ_LIB) : $(BUILD)/memlz/memlz.c
	$(CC) -O3 $(CFLAGS) $(MEMLZ_FLAGS) -DMEMLZ_IMPLEMENTATION $< -c -o $@
OB += $(MEMLZ_LIB)
endif

ifneq ($(if $(wildcard miniz/.),$(if $(filter 0,$(MINIZ)),,1)),)
PLG_FLAGS+=-D_MINIZ -I$(BUILD)/miniz
MINIZ_SRCS := $(wildcard miniz/*.[ch]) $(wildcard miniz/CMakeLists.txt) 
MINIZ_LIB = $(BUILD)/miniz/libminiz.a
$(MINIZ_LIB): $(MINIZ_SRCS)
	$(CMAKE) -S miniz -B $(BUILD)/miniz -DCMAKE_INSTALL_PREFIX=$(BUILD) -DPROJECT_NAME=tb -DCMAKE_C_COMPILER=$(CC)
	$(CMAKE) --build $(BUILD)/miniz --config Release
LIBS += $(MINIZ_LIB)
endif

ifneq ($(if $(wildcard minlz/.),$(if $(filter 0,$(MINLZ)),,1)),)
PLG_FLAGS+=-D_MINLZ -I$(BUILD)/minlz
MINLZ_SRCS := $(wildcard turbobench_/minlz/*.*)
MINLZ_LIB = $(BUILD)/minlz/libmlz.a
$(MINLZ_LIB): $(MINLZ_SRCS)
	@mkdir -p $(BUILD)/minlz
	go -C turbobench_/minlz get minlz-cbind
	go -C turbobench_/minlz build -buildmode=c-archive -o $(abspath $@) .
LIBS += $(MINLZ_LIB)
endif

ifneq ($(if $(wildcard misa77/.),$(if $(filter 0,$(MISA77)),,1)),)
PLG_FLAGS += -D_MISA77
MISA77_SRCS := $(wildcard misa77/src/*.cpp) $(wildcard misa77/src/*/*.*) $(wildcard misa77/src/*/*/*.*)
MISA77_LIB = $(BUILD)/misa77/libmisa77.a
ifdef CROSS
MISA77_CMAKE=-DCMAKE_CXX_COMPILER=$(CXX) -DCMAKE_SYSTEM_PROCESSOR=$(CROSS) -DMISA77_MARCH=$(MARCH)
endif

ifeq ($(OS), Windows)
MISA77_FLAGS := -DMISA77_ASM=OFF
endif
$(MISA77_LIB): $(MISA77_SRCS)
	$(CMAKE) -S misa77 -B $(BUILD)/misa77 -DMISA77_BUILD_TESTS=OFF -DMISA77_BUILD_CLI=OFF $(MISA77_FLAGS)
	$(CMAKE) --build $(BUILD)/misa77 --config Release
LIBS += $(MISA77_LIB)
endif

ifneq ($(if $(wildcard misa77_NOCMAAKE/.),$(if $(filter 0,$(MISA77)),,1)),)
PLG_FLAGS += -D_MISA77
MISA77_SRC := misa77/src
ifeq ($(ARCH),x86_64)
  $(BUILD)/$(MISA77_SRC)/%_sse2.o: MISA77_FLAGS += -march=x86-64
  $(BUILD)/$(MISA77_SRC)/%_avx2.o: MISA77_FLAGS += $(_AVX2)
  MISA77_VOBJS := isa/target_sse2.o isa/target_avx2.o
else ifeq ($(ARCH),aarch64)
  MISA77_VOBJS := isa/target_neon.o
endif

$(BUILD)/$(MISA77_SRC)/%.o: $(MISA77_SRC)/%.cpp
	@mkdir -p $(@D)
	$(CXX) -O3 $(MISA77_FLAGS) -std=c++23 -Imisa77/include -I$(MISA77_SRC) -c $< -o $@

MISA77_SRCS := $(wildcard $(MISA77_SRC)/*.cpp)
MISA77_OBJS += $(call obj,$(MISA77_SRCS) $(MISA77_SRC)/isa/target_portable.o) $(addprefix $(BUILD)/$(MISA77_SRC)/,$(MISA77_VOBJS))
MISA77_LIB = $(BUILD)/misa77/libmisa77.a
$(MISA77_LIB): $(MISA77_OBJS) | $(BUILD)/misa77
	$(AR) rcs $@ $^
LIBS += $(MISA77_LIB)
endif

ifneq ($(wildcard mzip0/.),)
PLG_FLAGS+=-D_MZIP
OB += mzip.o mzip/ppmd/Ppmd7.o mzip/ppmd/Ppmd7Dec.o mzip/ppmd/Ppmd7Enc.o
endif

#---- O --------------------------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard openzl/.),$(if $(filter 0,$(OPENZL)),,1)),)
ifdef CROSS  # NOTWORKING
#OPENZL_LIB = $(BUILD)/openzl/libopenzl.a
#$(OPENZL_LIB): $(OPENZL_SRCS)
#	export CC=$(CROSS)-linux-gnu-gcc
#	export CXX=$(CROSS)-linux-gnu-g++
#	$(CMAKE) -S openzl -B $(BUILD)/openzl -DCMAKE_C_COMPILER=$(CROSS)-linux-gnu-gcc -DCMAKE_CXX_COMPILER=$(CROSS)-linux-gnu-g++
#	$(CMAKE) --build $(BUILD)/openzl --config Release
else
PLG_FLAGS += -D_OPENZL -Iopenzl/include -Iopenzl/src
OPENZL_BDIR := $(BUILD)/openzl
OPENZL_LIB  := $(OPENZL_BDIR)/libopenzl.a
OPENZL_CMAKE_FILES := $(shell find openzl -type f \( -name 'CMakeLists.txt' -o -name '*.cmake' \))
OPENZL_SRCS := $(shell find openzl -type f \( -name '*.c' -o -name '*.h' -o -name '*.cpp' -o -name '*.cc' \))
OPENZL_CLIBS :=
OPENZL_CMAKE_FLAGS :=
ifneq ($(OS), Windows)  #build error in Windows #ifeq ($(filter Windows,$(OS))$(filter riscv64,$(ARCH)),) 
PLG_FLAGS += -D_OZLCSV
OPENZL_CLIBS := $(OPENZL_BDIR)/custom_parsers/libcustom_parsers.a $(OPENZL_BDIR)/custom_parsers/csv/libcsv_parser.a $(OPENZL_BDIR)/custom_parsers/shared_components/libshared_components.a
else
OPENZL_CMAKE_FLAGS := -DOPENZL_BUILD_CPP=OFF -DOPENZL_BUILD_CUSTOM_PARSERS=OFF -DOPENZL_BUILD_CLI=OFF
endif
LIBS += $(OPENZL_LIB) $(OPENZL_CLIBS)
$(OPENZL_BDIR)/CMakeCache.txt: $(OPENZL_CMAKE_FILES)
	$(CMAKE) -S openzl -B $(OPENZL_BDIR) -DCMAKE_BUILD_TYPE=Release -DOPENZL_ALLOW_INTROSPECTION=OFF -DOPENZL_INSTALL=OFF -DOPENZL_BUILD_TOOLS=OFF -DOPENZL_BUILD_EXAMPLES=OFF $(OPENZL_CMAKE_FLAGS)
	@touch $@
$(OPENZL_LIB) $(OPENZL_CLIBS): $(OPENZL_BDIR)/CMakeCache.txt $(OPENZL_SRCS)
	$(CMAKE) --build $(OPENZL_BDIR) --config Release
	@touch $(OPENZL_LIB) $(OPENZL_CLIBS)   # ensure Make sees them as up-to-date
endif
endif

# Oodle library required for benchmarking only:
# - Windows: oo2core_9_win64.dll
# - Linux x64: liboo2corelinux64.so.9
# - Linux ARM64: liboo2corelinuxarm64.so.9
# Place the appropriate file in the current directory (or adjust the search path).
#
# IMPORTANT: Oodle is proprietary technology owned by Epic Games / RAD Game Tools and is licensed under the Unreal Engine EULA.
# You must obtain the library yourself from a properly licensed Unreal Engine installation (or an official Epic/RAD source). Do not redistribute the library.
# This project does not provide or host the Oodle binaries.
# The user must supply a properly licensed copy of the Oodle SDK (obtained via a valid Unreal Engine installation or official Epic/RAD channels)
# and place it in a local directory named "OodleUE" with the expected structure.
# symlink your OODLE_ROOT to pivco-huffman/ext/oodle
# cmake -S OodleUE/build -B OodleUE/build-out -DCMAKE_BUILD_TYPE=Release && cmake --build OodleUE/build-out
OODLE_ROOT ?= OodleUE
ifneq ($(and $(wildcard pivco-huffman/.),$(wildcard $(OODLE_ROOT)/.)),)
PLG_FLAGS+=-D_OODLE -D_OODLE_EC
ifndef CROSS
OODLE_DIR := $(OODLE_ROOT)/Engine/Source/Runtime/OodleDataCompression/Sdks/2.9.16
CXXFLAGS += -I$(OODLE_DIR)/src/oodle2/core -I$(OODLE_DIR)/src/oodle2/core/public -DOODLE_IMPORT_LIB
OODLE_SRCS := $(wildcard $(OODLE_DIR)/src/oodle2/core/*.cpp) \
              $(wildcard $(OODLE_DIR)/src/oodle2/core/public/*.cpp) \
              $(wildcard $(OODLE_DIR)/src/oodle2/base/*.cpp) \
              $(wildcard $(OODLE_DIR)/include/*.cpp)
ifeq ($(OS),Windows)
OODLE_STATIC_LIB := $(OODLE_DIR)/lib/Win64/oo2core_win64.lib
else ifeq ($(OS),Darwin)
OODLE_STATIC_LIB := $(OODLE_DIR)/lib/Mac/liboo2coremac64.a
else ifeq ($(ARCH),aarch64)
OODLE_STATIC_LIB := $(OODLE_DIR)/lib/LinuxArm64/liboo2corelinuxarm64.a
else ifeq ($(ARCH),x86_64)
OODLE_STATIC_LIB := $(OODLE_DIR)/lib/Linux/liboo2corelinux64.a
else
OODLE_STATIC_LIB := pivco-huffman/ext/oodle/build-out/ar/liboodle-data-static.a
endif
OB += $(call obj,pivco-huffman/extras/bench/bench_oodle_wrapper.o)
LIBS += $(OODLE_STATIC_LIB)
endif
endif

#--- P --------------------------------------------------------------------------------------------------------------------
#--- R ------------------------------------------------------------------------------------------------------------------
ifneq ($(RUST), 0) #### Rust static library (ruststatic) 
#ifeq ($(OS), Linux)
RUST_DIR          := turbobench_
RUST_PKG_NAME     := ruststatic
RUST_TARGET_DIR   := $(BUILD)/rust
RUST_MANIFEST_DIR := $(BUILD)/ruststatic_manifest
RUST_MANIFEST     := $(RUST_MANIFEST_DIR)/Cargo.toml
ifeq ($(ARCH),x86_64)
RUSTFLAGS_EXTRA := -C target-feature=+bmi1,+bmi2,+lzcnt,+avx2
endif

RUST_FEATURES :=
ifneq ($(wildcard Glyd/.),)
  RUST_FEATURES += glyd
  PLG_FLAGS += -D_GLYD
endif
ifneq ($(wildcard density/.),)
  RUST_FEATURES += density
  PLG_FLAGS += -D_DENSITY
endif
ifneq ($(wildcard mbrotli/.),)
  RUST_FEATURES += mbrotli
  PLG_FLAGS += -D_MBROTLI
endif
ifneq ($(wildcard minlz-rs/.),)
  RUST_FEATURES += minlz
  PLG_FLAGS += -D_MINLZRS
endif
ifneq ($(wildcard mzstd/.),)
  RUST_FEATURES += mzstd
  PLG_FLAGS += -D_MZSTD
endif
ifneq ($(wildcard orz/.),)
  RUST_FEATURES += orz
  PLG_FLAGS += -D_ORZ
endif
ifneq ($(wildcard pulsar-best/.),)
  RUST_FEATURES += pulsar
  PLG_FLAGS += -D_PULSAR
endif
ifneq ($(wildcard zlib-rs/.),)
  RUST_FEATURES += zlib-rs
  PLG_FLAGS += -D_ZLIB_RS
  RUST_FEATURES += libz-rs-sys/custom-prefix
  RUST_EXP := LIBZ_RS_SYS_PREFIX="zz_"
endif
ifneq ($(wildcard turbobench_/simdlz0/.),)
  RUST_FEATURES += simdlz
  PLG_FLAGS += -D_SIMDLZ
endif

ifneq ($(wildcard pcodec/.),)
  RUST_FEATURES += pcodec
  PLG_FLAGS += -D_PCODEC
PCODEC_SRC   := pcodec
PCODEC_SRCS  := $(shell find $(PCODEC_SRC) -type f -name '*.rs' -print 2>/dev/null; find $(PCODEC_SRC) -type f -name '*.toml' -print 2>/dev/null)
PCODEC_BUILD := $(BUILD)/pcodec
PCO_C_BUILD  := $(PCODEC_BUILD)/pco_c
$(PCO_C_BUILD)/Cargo.toml: $(PCODEC_SRCS)
	@mkdir -p $(PCODEC_BUILD)
	cp -a $(PCODEC_SRC)/. $(PCODEC_BUILD)/
	sed -i.bak 's/crate-type = \["cdylib", "staticlib"\]/crate-type = ["rlib", "cdylib", "staticlib"]/' $(PCO_C_BUILD)/Cargo.toml
PCO_C_ABS := $(shell cygpath -m '$(abspath $(PCO_C_BUILD))' 2>/dev/null || echo '$(abspath $(PCO_C_BUILD))')
endif

ZMASH_CAPI_CARGO :=
ifneq ($(wildcard zmash/.),)
RUST_FEATURES += zmash
PLG_FLAGS += -D_ZMASH -Izmash/capi/include
ZMASH_SRCS       := $(shell find zmash -type f \( -name '*.rs' -o -name '*.toml' \) -print 2>/dev/null)
ZMASH_BUILD      := $(BUILD)/zmash
ZMASH_CAPI_BUILD := $(ZMASH_BUILD)/capi
$(ZMASH_CAPI_BUILD)/Cargo.toml: $(ZMASH_SRCS) makefile
	rm -rf $(ZMASH_BUILD) $(RUST_TARGET_DIR)/release/build/zmash-capi-* $(RUST_TARGET_DIR)/release/build/zmash-*
	@mkdir -p $(ZMASH_BUILD)
	cp -Rp zmash/. $(ZMASH_BUILD)/
	rm -rf $(ZMASH_BUILD)/.git $(ZMASH_BUILD)/target
	# BSD sed: [[:space:]] instead of \s, no \b
	sed -i.bak -E \
		-e 's|^name[[:space:]]*=[[:space:]]*"zmash"[[:space:]]*$$|name = "zmash_capi"|' \
		-e 's|^[[:space:]]*crate-type[[:space:]]*=.*$$|crate-type = ["rlib"]|' \
		$(ZMASH_CAPI_BUILD)/Cargo.toml
	@echo "--> disable zmash capi build.rs (it builds its own no_std rlib -> E0152)"
	sed -i -E '/^[[:space:]]*build[[:space:]]*=/d' $(ZMASH_CAPI_BUILD)/Cargo.toml
	rm -f $(ZMASH_CAPI_BUILD)/build.rs
	@echo "--> strip panic_handler / lang items / global_allocator"
	@find $(ZMASH_BUILD) -name '*.rs' -print | \
		while IFS= read -r f; do \
			sed -i.bak -E \
				-e 's/#\[panic_handler\]/#[cfg(any())]/g' \
				-e 's/#\[lang([[:space:]=])/#[cfg(any())] #[lang\1/g' \
				-e 's/#\[global_allocator\]/#[cfg(any())]/g' \
				"$$f"; \
		done
	# fail fast with a clear message instead of a cryptic rustc error
	@grep -q '^[[:space:]]*crate-type[[:space:]]*=[[:space:]]*\["rlib"\]' $(ZMASH_CAPI_BUILD)/Cargo.toml \
		|| { echo "ERROR: capi crate-type patch did not apply"; exit 1; }
	@cat $(ZMASH_CAPI_BUILD)/Cargo.toml

ZMASH_CAPI_CARGO = $(ZMASH_CAPI_BUILD)/Cargo.toml
endif

SZSTD_CAPI_CARGO :=
ifneq ($(wildcard structured-zstd_disabled/.),)
  RUST_FEATURES += szstd
  PLG_FLAGS += -D_SZSTD
SZSTD_SRC        := structured-zstd
SZSTD_SRCS       := $(shell find $(SZSTD_SRC)  -type f -name '*.rs' -print 2>/dev/null; find $(SZSTD_SRC)  -type f -name '*.toml' -print 2>/dev/null)
SZSTD_CAPI_SRC   := $(SZSTD_SRC)/c-api
SZSTD_CAPI_BUILD := $(BUILD)/structured-zstd
$(SZSTD_CAPI_BUILD)/Cargo.toml: $(SZSTD_SRCS)
	cp -a $(SZSTD_CAPI_SRC)/. $(SZSTD_CAPI_BUILD)/
	sed -i.bak -E \
		-e 's|^name = "structured_zstd"$$|name = "structured_zstd_c"|' \
		-e 's|crate-type = \["cdylib", "staticlib"\]|crate-type = ["rlib", "cdylib", "staticlib"]|' \
		-e 's|crate-type = \["staticlib", "cdylib"\]|crate-type = ["rlib", "cdylib", "staticlib"]|' \
		-e 's|path = "\.\./zstd"|path = "$(abspath $(SZSTD_SRC)/zstd)"|' $(SZSTD_CAPI_BUILD)/Cargo.toml
SZSTD_CAPI_CARGO = $(SZSTD_CAPI_BUILD)/Cargo.toml
endif

ifneq ($(wildcard ultrazip/.),)
  RUST_FEATURES += ultrazip
  PLG_FLAGS += -D_ULTRAZIP
endif

comma := ,
empty :=
space := $(empty) $(empty)
RUST_FEATURES_CSV := $(subst $(space),$(comma),$(strip $(RUST_FEATURES)))
RUST_FEATURES_ARG := $(if $(RUST_FEATURES_CSV),--features=$(RUST_FEATURES_CSV))

wpath = $(subst \,/,$(shell cygpath -m '$(abspath $(1))' 2>/dev/null || echo '$(abspath $(1))'))

# ---------- generate ruststatic manifest (patches run first) ----------
$(RUST_MANIFEST): $(RUST_DIR)/Cargo.toml | $(PCO_C_BUILD)/Cargo.toml $(ZMASH_CAPI_CARGO) $(SZSTD_CAPI_CARGO)
	@echo "--> generating $(RUST_MANIFEST)"
	@mkdir -p $(RUST_MANIFEST_DIR)
	cp $(RUST_DIR)/Cargo.toml $@
	cp -a $(RUST_DIR)/src $(RUST_MANIFEST_DIR)/
	sed -i.bak -E \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./density"|path = "$(call wpath,density)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./Glyd"|path = "$(call wpath,Glyd)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./mbrotli/mbrotli-ffi"|path = "$(call wpath,mbrotli/mbrotli-ffi)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./mzstd/mzstd-ffi"|path = "$(call wpath,mzstd/mzstd-ffi)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./turbobench_/minio-minlz"|path = "$(call wpath,turbobench_/minio-minlz)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./turbobench_/orz-ffi"|path = "$(call wpath,turbobench_/orz-ffi)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./pcodec/pco_c"|path = "$(PCO_C_ABS)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./pulsar-best"|path = "$(call wpath,pulsar-best)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./zmash/capi"|path = "$(call wpath,$(ZMASH_CAPI_BUILD))"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./turbobench_/ultrazip-ffi"|path = "$(call wpath,turbobench_/ultrazip-ffi)"|' \
		-e 's|path[[:space:]]*=[[:space:]]*"\.\./zlib-rs/libz-rs-sys"|path = "$(call wpath,zlib-rs/libz-rs-sys)"|' $@

#		-e 's|path\s*=\s*"\.\./turbobench_/simdlz"|path = "$(abspath turbobench_/simdlz)"|' \
#		-e 's|path\s*=\s*"\.\./structured-zstd/c-api"|path = "$(abspath $(SZSTD_CAPI_BUILD))"|' 

ifdef CROSS
RUST_TARGET  = --target $(CROSS)gc-unknown-linux-gnu
RUST_LIB     = $(RUST_TARGET_DIR)/$(CROSS)gc-unknown-linux-gnu/release/lib$(RUST_PKG_NAME).a
RUST_EXP    += CARGO_TARGET_RISCV64GC_UNKNOWN_LINUX_GNU_LINKER=riscv64-linux-gnu-gcc
else
RUST_TARGET :=
RUST_LIB    := $(RUST_TARGET_DIR)/release/lib$(RUST_PKG_NAME).a
endif

#RUST_SZSTD_MAP := $(RUST_TARGET_DIR)/szstd-redefine.syms

$(RUST_LIB): $(RUST_MANIFEST)
	$(RUST_EXP) RUSTFLAGS="$(RUSTFLAGS_EXTRA) -C panic=abort" cargo build --release $(RUST_TARGET) --manifest-path=$(RUST_MANIFEST) --target-dir=$(RUST_TARGET_DIR) $(RUST_FEATURES_ARG)

#	@nm -g --defined-only $@ 2>/dev/null | \
#		awk '/ ZSTD_/{print $$3, "szstd_" $$3} / ZDICT_/{print $$3, "szstd_" $$3}' | sort -u > $(RUST_SZSTD_MAP)
#	@if [ -s $(RUST_SZSTD_MAP) ]; then \
#		echo "--> objcopy --redefine-syms ($(shell wc -l < $(RUST_SZSTD_MAP)) symbols)"; \
#		objcopy --redefine-syms=$(RUST_SZSTD_MAP) $@ $@.szstd; \
#		mv -f $@.szstd $@; \
#	else \
#		echo "--> no ZSTD_/ZDICT_ symbols to rename"; \
#	fi

rustlib: $(RUST_LIB)
LIBS += $(RUST_LIB)
ifeq ($(OS),Windows)
LDFLAGS += -lsynchronization -lws2_32 -lntdll -luserenv
endif
.PHONY: rustlib
#endif # OS == Linux
endif # RUST != 0

#--- S ---------------------------------------------------------------------------------------------------------------------------
ifneq ($(wildcard snappy0/.),)
# configure or copy directory "snappy_/*" to "snappy"
ifneq (,$(wildcard snappy/snappy-stubs-public.h))
CXXFLAGS+=-D_SNAPPY
OB+=$(call obj,snappy/snappy-sinksource.o snappy/snappy-stubs-internal.o snappy/snappy.o)
endif
endif

ifneq ($(if $(wildcard snappy/.),$(if $(filter 0,$(SNAPPY)),,1)),)
PLG_FLAGS += -D_SNAPPY -I$(BUILD)/snappy
SNAPPY_SRCS := $(wildcard snappy/*.cc)  $(wildcard snappy/*.h) 
SNAPPY_LIB = $(BUILD)/snappy/libsnappy.a
$(SNAPPY_LIB): $(SNAPPY_SRCS)
	$(CMAKE) -S snappy -B $(BUILD)/snappy -DSNAPPY_BUILD_TESTS=OFF -DSNAPPY_BUILD_BENCHMARKS=OFF -DSNAPPY_INSTALL=OFF 
	$(CMAKE) --build $(BUILD)/snappy --config Release
LIBS += $(SNAPPY_LIB)
endif

#--- T ----------------------------------------------------------------------------------------------------------------------------
ifneq ($(wildcard tamp/.),)
PLG_FLAGS+=-D_TAMP
TAMP_DIR = tamp/tamp/_c_src/tamp
OB += $(call obj,$(TAMP_DIR)/common.o $(TAMP_DIR)/compressor.o $(TAMP_DIR)/decompressor.o)
endif

ifneq ($(wildcard tinyuz/.),)
PLG_FLAGS+=-D_TINYUZ 
TINYUZ_SRCS := tinyuz/compress/tuz_enc.cpp tinyuz/decompress/tuz_dec.c HDiffPatch/bsdiff_wrapper/bsdiff_wrapper.cpp HDiffPatch/bsdiff_wrapper/bspatch_wrapper.c
TINYUZ_LIB := $(BUILD)/tinyuz/libtinyuz.a
#TINYUZ_FLAGS:=
#ifeq ($(ARCH),riscv64)
#TINYUZ_FLAGS := $(CFLAGS)
#endif 
$(TINYUZ_LIB): $(TINYUZ_SRCS)
	@mkdir -p $(BUILD)/tinyuz
	$(MAKE) -C tinyuz BUILD=$(abspath $(BUILD)/tinyuz) DEF_FLAGS="-O3 -DNDEBUG -D_HPATCH_IS_USED_MULTITHREAD=0 -D_IS_USED_MULTITHREAD=0 $(CFLAGS)"
	@mv tinyuz/libtinyuz.a $(TINYUZ_LIB)
LIBS+=$(TINYUZ_LIB)
endif

ifneq ($(wildcard tovyCT/.),)
PLG_FLAGS+=-D_TOVYCT
TOVYCT_DIR = tovyCT/src/c
OB += $(call obj,$(TOVYCT_DIR)/tvct_crc.o $(TOVYCT_DIR)/tvct_guard.o $(TOVYCT_DIR)/tvct_kernels.o $(TOVYCT_DIR)/tvct_text.o) 
endif

ifneq ($(wildcard Turbo-Range-Coder/.),)
ifneq ($(ARCH),loongarch64)
PLG_FLAGS += -D_TURBORC
RC_DIR  := Turbo-Range-Coder
ifneq ($(wildcard ../Turbo-Range-Coder0/.),)
RC_DIR  := ../Turbo-Range-Coder
endif
RC_SRCS := $(wildcard $(RC_DIR)/*.[ch]) $(wildcard $(RC_DIR)/include_/*.h) 
RC_BDIR := $(BUILD)/Turbo-Range-Coder
RC_LIB  := $(RC_BDIR)/librc.a 
$(RC_LIB): $(RC_SRCS)
	@mkdir -p $(RC_BDIR)
	$(MAKE) -C $(RC_DIR) BUILD=$(abspath $(RC_BDIR)) DEFS="-D_NQUANT" 
LIBS += $(RC_LIB) $(RC_BDIR)/libsais.o $(RC_BDIR)/libsais16.o
LIBSAIS := 1
endif
endif

ifneq ($(wildcard turbosqueeze0/.),)
PLG_FLAGS+=-D_TSQ
TSQ_SRCS := $(shell find turbosqueeze -type f -name '*.cpp' -o -name '*.h')
TSQ_LIB = $(BUILD)/tsq/libturbosqueeze.a
$(TSQ_LIB): $(TSQ_SRCS)
	$(CMAKE) -S turbosqueeze -B $(BUILD)/tsq && $(MAKE) -C $(BUILD)/tsq
	$(CMAKE) --build $(BUILD)/tsq --config Release
LIBS += $(TSQ_LIB)
endif

#--- V -----------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard velo/.),$(if $(filter 0,$(VELO)),,1)),)
ifneq ($(ARCH),riscv64)
PLG_FLAGS+=-D_VELO
VELO_DIR=velo
VELO_SRCS := $(wildcard velo/src/*.*)
VELO_LIB = $(BUILD)/velo/build/libvelo.a
$(VELO_LIB):  $(VELO_SRCS)
	@mkdir -p $(BUILD)/velo
	$(MAKE) build/libvelo.a -C $(VELO_DIR)/velo BUILD=$(abspath $(BUILD)/velo) 
	mv $(VELO_DIR)/velo/build $(BUILD)/velo
LIBS += $(VELO_LIB)
endif
endif

#--- W ------------------------------------------------------------------------------------------------------------------
# wzip: WLZ4 and WZIP (plain C); WZIP's levels 7-13 find matches in threads of their own (t#)
ifneq ($(if $(wildcard wzip/.),$(if $(filter 0,$(WZIP)),,1)),)
PLG_FLAGS += -D_WZIP
WZIP_SRC := wzip/src
$(BUILD)/$(WZIP_SRC)/%.o: $(WZIP_SRC)/%.c
	@mkdir -p $(dir $@)
	$(CC) -O2 $(CFLAGS) -DNDEBUG -DWZIP_MULTITHREAD=1 -c $< -o $@
OB += $(call obj,$(addprefix $(WZIP_SRC)/,WLZ4.c WZIP_L.c WZIP_M.c WZIP_wrapper.c Huffman_Compress.c Huffman_Decompress.c))
endif

#--- X --------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard xz/.),$(if $(filter 0,$(XZ)),,1)),)
PLG_FLAGS += -D_XZ
XZ_SRCS := $(wildcard xz/src/*/*.[ch])  $(wildcard xz/src/liblzma/*/*.[ch]) 
XZ_LIB = $(BUILD)/xz/liblzma.a
ifdef CROSS
$(XZ_LIB): $(XZ_SRCS)
	export CC=$(CROSS)-linux-gnu-gcc && $(CMAKE) -S xz -B $(BUILD)/xz && $(MAKE) -C $(BUILD)/xz
	$(CMAKE) --build $(BUILD)/xz --config Release
else
$(XZ_LIB): $(XZ_SRCS)
	$(CMAKE) -S xz -B $(BUILD)/xz -DXZ_TOOL_XZDEC=OFF -DXZ_TOOL_LZMADEC=OFF -DXZ_TOOL_LZMAINFO=OFF -DXZ_TOOL_XZ=OFF -DXZ_TOOL_SCRIPTS=OFF -DXZ_DOC=OFF
	$(CMAKE) --build $(BUILD)/xz --config Release
endif
LIBS += $(XZ_LIB)
endif

#--- Z --------------------------------------------------------------------------------------------------------------------------
ifneq ($(if $(wildcard zlib/.),$(if $(filter 0,$(ZLIB)),,1)),)
PLG_FLAGS+=-D_ZLIB
ZD=zlib/
OB+=$(call obj,$(ZD)adler32.o $(ZD)crc32.o $(ZD)compress.o $(ZD)deflate.o $(ZD)infback.o $(ZD)inffast.o $(ZD)inflate.o $(ZD)inftrees.o $(ZD)trees.o $(ZD)uncompr.o $(ZD)zutil.o)
endif

ifneq ($(if $(wildcard zlib-ng/.),$(if $(filter 0,$(ZLIB_NG)),,1)),)
PLG_FLAGS += -D_ZLIB_NG -I$(BUILD)/zlib-ng
ZLIB_NG_SRCS := $(wildcard zlib-ng/*.[ch]) $(wildcard zlib-ng/arch/*/*.[ch]) 
ZLIB_NG_LIB = $(BUILD)/zlib-ng/libz-ng.a
ifdef CROSS
$(ZLIB_NG_LIB): $(ZLIB_NG_SRCS)
	export CC=$(CROSS)-linux-gnu-gcc && $(CMAKE) -S zlib-ng -B $(BUILD)/zlib-ng -DWITH_NEON=OFF -DBUILD_TESTING=OFF -DWITH_GTEST=OFF -DWITH_GZFILEOP=OFF 
	$(CMAKE) --build $(BUILD)/zlib-ng --config Release
	cp $(BUILD)/zlib-ng/zconf-ng.h zlib-ng_
else
$(ZLIB_NG_LIB): $(ZLIB_NG_SRCS)
	$(CMAKE) -S zlib-ng -B $(BUILD)/zlib-ng -DWITH_NEON=OFF -DBUILD_TESTING=OFF -DWITH_GTEST=OFF -DWITH_GZFILEOP=OFF
	$(CMAKE) --build $(BUILD)/zlib-ng --config Release 
endif
LIBS += $(ZLIB_NG_LIB)
endif

# zlib-turbo: zlib's output at levels 1-9, levels 4-9 searching on threads of their own (t#); built with Z_PREFIX, and
# z_errmsg renamed, to link beside zlib, and wrapped in turbobench_/zlib_turbo.c (its zlib.h cannot go in plugin.cc)
ifneq ($(if $(wildcard zlib-turbo/.),$(if $(filter 0,$(ZLIB_TURBO)),,1)),)
PLG_FLAGS += -D_ZLIB_TURBO
ZLIB_TURBO_FLAGS := -DZ_PREFIX -Dz_errmsg=zlib_turbo_errmsg -DZ_TURBO_THREADS -DZ_TURBO_SIMD
$(BUILD)/zlib-turbo/%.o: zlib-turbo/%.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(MARCH) $(CFLAGS) $(ZLIB_TURBO_FLAGS) $< -c -o $@
$(BUILD)/turbobench_/zlib_turbo.o: turbobench_/zlib_turbo.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(MARCH) $(CFLAGS) $(ZLIB_TURBO_FLAGS) $< -c -o $@
OB += $(call obj,$(addprefix zlib-turbo/,adler32.c compress.c crc32.c deflate.c infback.c inffast.c inflate.c inftrees.c trees.c uncompr.c zutil.c) turbobench_/zlib_turbo.c)
endif

ifneq ($(if $(wildcard zopfli/.),$(if $(filter 0,$(ZOPFLI)),,1)),)
PLG_FLAGS+=-D_ZOPFLI
ZOPFLI_SRCS := $(wildcard zopfli/src/zopfli/*.c) 
ZOPFLI_SRCS := $(filter-out %/zopfli_bin.c, $(ZOPFLI_SRCS))
OB += $(call obj,$(ZOPFLI_SRCS))
endif

ifneq ($(if $(wildcard zstd/.),$(if $(filter 0,$(ZSTD)),,1)),)
PLG_FLAGS += -D_ZSTD
ZSTD_C_SRCS := $(wildcard zstd/lib/common/*.c) $(wildcard zstd/lib/compress/*.c) $(wildcard zstd/lib/decompress/*.c) $(wildcard zstd/lib/dictBuilder/*.c)
ZSTD_S_SRCS := $(wildcard zstd/lib/decompress/*.S)
ZSTD_OBJS := $(call obj,$(ZSTD_C_SRCS))
$(ZSTD_OBJS): $(BUILD)/%.o: %.c | $(BUILD)
	@mkdir -p $(dir $@)
	$(CC) -O3 -w -Izstd/lib -Izstd/lib/common -DZSTD_MULTITHREAD -c $< -o $@
OB += $(ZSTD_S_SRCS)
ZSTD_LIB = $(BUILD)/zstd/libzstd.a
$(ZSTD_LIB): $(ZSTD_OBJS) | $(BUILD)/zstd
	$(AR) rcs $@ $^
LIBS += $(ZSTD_LIB)
endif

ifneq ($(if $(wildcard zpaq/.),$(if $(filter 0,$(ZPAQ)),,1)),)
ifneq ($(OS),Darwin)
PLG_FLAGS+=-D_ZPAQ
CXXFLAGS+=-Izpaq
ifneq ($(HAVE_OPENMP),0)
$(BUILD)/libzpaq_omp.cpp: zpaq/libzpaq.cpp
	(echo '#include <omp.h>'; cat $<) > $@
CXXFLAGS+=$(OMP_CFLAGS) 
OB+=$(call obj,$(BUILD)/libzpaq_omp.o)
else
OB+=$(call obj,zpaq/libzpaq.o)
endif
ifneq ($(ARCH),x86_64)
  CXXFLAGS+= -DNOJIT
endif
endif
endif

ifneq ($(if $(wildcard zxc/.),$(if $(filter 0,$(ZXC)),,1)),)
ifeq ($(ARCH),riscv64)
PLG_FLAGS += -D_ZXC 
ZXCDIR = zxc/src/lib
ZXC_BUILD = $(CC) -O3 -DZXC_STATIC_DEFINE -DNDEBUG -I$(ZXCDIR)/vendors $(ZXC_FLAGS) $< -c -o $@

define ZXC_RULE
$$(BUILD)/$$(ZXCDIR)/%$(1).o: ZXC_FLAGS = $(2)
$$(BUILD)/$$(ZXCDIR)/%$(1).o: $$(ZXCDIR)/%.c
	@mkdir -p $$(dir $$@)
	$$(ZXC_BUILD)
endef
$(eval $(call ZXC_RULE,,))
$(eval $(call ZXC_RULE,_default,-DZXC_FUNCTION_SUFFIX=_default))
$(eval $(call ZXC_RULE,_avx2,-mavx2 -mbmi -mbmi2 -mlzcnt -mno-avx512f -DZXC_FUNCTION_SUFFIX=_avx2 -DZXC_USE_AVX2))
$(eval $(call ZXC_RULE,_avx512,-mavx512bw -mbmi2 -DZXC_FUNCTION_SUFFIX=_avx512 -DZXC_USE_AVX512))
$(eval $(call ZXC_RULE,_neon,$(_SSE) -DZXC_FUNCTION_SUFFIX=_neon -DZXC_USE_NEON64))
ZXC_OBJS = common driver dispatch compress_default decompress_default dict_default huffman_default pivco_tables seekable 

ifeq ($(ARCH),x86_64)
  ZXC_OBJS += $(foreach e,avx2 avx512,compress_$(e) decompress_$(e) huffman_$(e)) 
else ifeq ($(ARCH),aarch64)
  ZXC_OBJS += $(foreach e,neon,compress_$(e) decompress_$(e) huffman_$(e))
endif
ZXCOBJS := $(call obj,$(patsubst %,$(ZXCDIR)/zxc_%.o,$(ZXC_OBJS)))

ZXC_LIB = $(BUILD)/zxc/libzxc.a
$(ZXC_LIB): $(ZXCOBJS) | $(BUILD)/zxc
	$(AR) rcs $@ $^
LIBS += $(ZXC_LIB)
else
ifndef CROSS
PLG_FLAGS += -D_ZXC 
ZXC_SRCS := $(wildcard zxc/*.c)
ZXC_LIB = $(BUILD)/zxc/libzxc.a
ZXC_CMAKE=-DCMAKE_C_COMPILER=$(CC) 
ifdef CROSS
ZXC_CMAKE+= -DCMAKE_SYSTEM_PROCESSOR=$(CROSS)
endif

$(ZXC_LIB): $(ZXC_SRCS)
	$(CMAKE) -S zxc -B $(BUILD)/zxc $(ZXC_CMAKE) -DZXC_BUILD_TESTS=0 -DZXC_BUILD_CLI=0 -DZXC_INSTALL=0
	$(CMAKE) --build $(BUILD)/zxc --config Release
LIBS += $(ZXC_LIB)
endif
endif
endif

#------------------------- Entropy coder -----------------------------------------
# First download or clone aomedia (git clone https://aomedia.googlesource.com/aom) into TurboBench directory
# after cmake, put the generated "aom_config.h" into the aom directory
# or copy aom_/aom_config.h to aom
ifneq ($(wildcard EC/aom/.),)
PLG_FLAGS+=-D_AOM
OB+=$(call obj,EC/aom_/aom.o EC/aom/aom_dsp/entenc.o EC/aom/aom_dsp/entdec.o EC/aom/aom_dsp/entcode.o)
#OB+=daala_/daala.o
endif

# First download or clone daala (https://github.com/xiph/daala) into TurboBench directory
ifneq ($(wildcard EC/daala/.),)
PLG_FLAGS+=-D_DAALA
OB+=$(call obj,EC/daala_/daala.o)
endif

ifneq ($(if $(wildcard EC/fastac/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_FASTAC
OB+=$(call obj,EC/fastac/arithmetic_codec.o)
endif

ifneq ($(if $(wildcard EC/fasthf/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_FASTHF
OB+=$(call obj,EC/fasthf/binary_codec.o)
endif

FSE := EC/FiniteStateEntropy
ifneq ($(wildcard EC/FiniteStateEntropy/.),)
PLG_FLAGS+=-D_FSE 
#-D_FSEHUF
#OB+=$(call obj,$(LB)EC/FiniteStateEntropy/lib/fse_compress.o $(LB)EC/FiniteStateEntropy/lib/fse_decompress.o $(LB)EC/FiniteStateEntropy/lib/entropy_common.o)
endif

ifneq ($(if $(wildcard EC/fpaq0p/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_FPAQ0P
OB+=$(call obj,EC/fpaq0p/fpaq0p_sh.o)
endif

ifneq ($(if $(wildcard EC/FPC/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_FPC
OB+=$(call obj,EC/FPC/fpc.o)
endif

ifdef FREQTAB
PLG_FLAGS+=-D_FREQTAB

ifdef FREQTABO
FREQOPT=-march=skylake -fwhole-program -fpermissive -fstrict-aliasing -fomit-frame-pointer -I../Lib3 -I../Lib -fno-stack-protector -fno-stack-check -fno-check-new -fno-exceptions \
  -fno-rtti -fno-operator-names -flto -ffat-lto-objects -Wl,-flto -fuse-linker-plugin -Wl,-O -Wl,--sort-common -Wl,--as-needed -ffunction-sections

$(BUILD)/EC/freqtab/src/c_mem.o: EC/freqtab/src/c_mem.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(FREQOPT) -O3 -std=c++11 $< -c -o $@

$(BUILD)/EC/freqtab/src/model.o: EC/freqtab/src/model.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(FREQOPT) -O3 -march=skylake -std=c++11 $< -c -o $@
endif

OB+=$(call obj,EC/freqtab/src/c_mem.o EC/freqtab/src/coder/model.o)
endif

ifdef GANS
PLG_FLAGS+=-D_GANS
OB+=$(call obj,EC/rans.o EC/head_cbloom.o)
endif

ifneq ($(PIVCO), 0)
ifneq ($(wildcard pivco-huffman/.),)
ifndef CROSS
PIVCODIR   = pivco-huffman
PLG_FLAGS  += -D_PIVCOHUF -I$(PIVCODIR)/include
PIVCO_BDIR = $(BUILD)/$(PIVCODIR)
PIVCO_SRCS := $(shell find $(PIVCODIR)/src -type f \( -name '*.c' -o -name '*.cpp' -o -name '*.cc' \))
PIVCO_CMAKE_FILES := $(shell find $(PIVCODIR) -maxdepth 2 -name 'CMakeLists.txt')
PIVCO_LIB   = $(PIVCO_BDIR)/libpivco_huffman_local.o
$(PIVCO_LIB): $(PIVCO_SRCS) $(PIVCO_CMAKE_FILES)
	mkdir -p $(PIVCO_BDIR)
	$(CMAKE) -S $(PIVCODIR) -B $(PIVCO_BDIR) -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS="-Wno-format" -DCMAKE_VERBOSE_MAKEFILE=ON
	$(CMAKE) --build $(PIVCO_BDIR) --target pivco_huffman_local -j 
OB += $(PIVCO_LIB)
# PHAZ: PivCo-Huffman entropy transplant onto zstd (full LZ+entropy compressor; level = zstd level). Built from the pivco-huffman submodule's extras/phaz via
# its own build.sh: patches a private zstd copy (TurboBench's pinned zstd/ SHA 5233c58e) and merges it + pivco into phaz_local.o exporting only
# phaz_compress / phaz_decompress. Requires: git submodule update --init --recursive pivco-huffman zstd
ifneq ($(PHAZ), 0)
PLG_FLAGS     += -D_PHAZ
PHAZ_DIR      = $(PIVCODIR)/extras/phaz
PHAZ_BDIR     = $(PIVCODIR)/build
PHAZ_LIB      = $(PIVCO_BDIR)/phaz_local.o
$(PHAZ_LIB): $(PIVCO_SRCS) $(PIVCO_CMAKE_FILES)
	@mkdir -p $(PHAZ_BDIR)
	$(CMAKE) -S $(PIVCODIR) -B $(PHAZ_BDIR) -DCMAKE_BUILD_TYPE=Release 
#-DCMAKE_C_FLAGS="-Wno-format -Wno-error=unused-variable" -DCMAKE_CXX_FLAGS="-Wno-format -Wno-error=unused-variable"
	$(CMAKE) --build $(PHAZ_BDIR) --target pivco_huffman_local -j 
	ZSTD_SRC=$(abspath zstd) MARCH="$(MARCH)" CC=$(CC) PH=$(PIVCODIR) CFLAGS="$(CFLAGS) -Wno-error=unused-variable" bash $(PHAZ_DIR)/tools/build.sh
	cp $(PHAZ_DIR)/build/phaz_local.o $(PIVCO_BDIR)
OB += $(PHAZ_LIB)
endif
LDFLAGS += -lm
endif
endif
endif

ifdef RECIPARITH
PLG_FLAGS+=-D_RECIPARITH
OB+=$(call obj,EC/recip_arith_/reciparith.o)
endif

ifneq ($(if $(wildcard EC/rgc/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_RGC
OB+=$(call obj,EC/rgc/src/rgc/rgc.o)
endif

ifneq ($(and $(wildcard EC/sserangecoding/.),$(filter x86_64,$(ARCH))),)
$(BUILD)/EC/sserangecoding/sserangecoder.o: EC/sserangecoding/sserangecoder.cpp
	@mkdir -p $(dir $@)
	$(CXX) -c -O3 $(CFLAGS) -march=corei7-avx -mtune=corei7-avx -mno-aes EC/sserangecoding/sserangecoder.cpp -o $@

PLG_FLAGS+=-D_SSERC
OB+=$(BUILD)/EC/sserangecoding/sserangecoder.o
endif

ifneq ($(wildcard EC/subotin/.),)
PLG_FLAGS+=-D_SUBOTIN
OB+=$(call obj,EC/subotin_/subotin.o)
endif

ifneq ($(if $(wildcard EC/vecrc/.),$(if $(filter 0,$(EC)),,1)),)
PLG_FLAGS+=-D_VECRC
OB+=$(call obj,EC/vecrc/vector_rc.o)
endif

#OB+=FastARI/FastAri.o
#OB+=nibrans/tenc.o nibrans/tdec.o
#OB+=fqz0/f_o0.o
#OB+=ppmdec/ppmdec.o
#OB+=ans_nania/narans.o
#OB+=marlin/src/compress.o marlin/src/configuration.o marlin/src/decompress.o marlin/src/dictionary.o marlin/src/marlin.o
#endif
#ifeq ($(NCOMP1), 0)
#OB+=FiniteStateEntropy/lib/fse.o FiniteStateEntropy/lib/huff0.o
#endif
#OB+=fsc/fsc_enc.o fsc/fsc_dec.o fsc/fsc_utils.o fsc/bits.o fsc/histo.o fsc/alias.o
#OB+=polar/polar.o fpaqc/fpaqc.o
#-------------------- Encoding ------------------------
ifneq ($(wildcard Turbo-Run-Length-Encoding/.),)
ifneq ($(ARCH),loongarch64)
PLG_FLAGS+=-D_TURBORLE

TRLEDIR = Turbo-Run-Length-Encoding
BUILD_TRLE = $(CC) -O3 $(TRLE_FLAGS) $< -c -o $@

$(BUILD)/$(TRLEDIR)/%.o: TRLE_FLAGS = $(_AVX2) -w -fstrict-aliasing -falign-loops=32 $(DEBUG)
$(BUILD)/$(TRLEDIR)/%.o: $(TRLEDIR)/%.c
	@mkdir -p $(dir $@)
	$(BUILD_TRLE)

OB+=$(BUILD)/$(TRLEDIR)/trlec.o $(BUILD)/$(TRLEDIR)/trled.o

PLG_FLAGS+=-D_MRLE
OB+=$(call obj,Turbo-Run-Length-Encoding/ext/mrle.o)
endif
endif

ifneq ($(wildcard hypersonic-rle-kit/.),)
PLG_FLAGS+=-D_HRLE
HRLE=hypersonic-rle-kit

$(BUILD)/$(HRLE)/src/simd_platform.o: $(HRLE)/src/simd_platform.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -mxsave $(MARCH) $(CFLAGS) $< -c -o $@

OB+=$(call obj,$(HRLE)/src/rle_sh.o $(HRLE)/src/rle8_extreme_cpu.o $(HRLE)/src/rle8_low_entropy_cpu.o $(HRLE)/src/rle8_low_entropy_short_cpu.o $(HRLE)/src/rle8_mmtf.o \
  $(HRLE)/src/rle24_extreme_cpu.o $(HRLE)/src/rle48_extreme_cpu.o $(HRLE)/src/rle128_extreme_cpu.o \
  $(HRLE)/src/rleX_extreme_cpu.o $(HRLE)/src/rle8_mmtf.o)
OB+=$(BUILD)/$(HRLE)/src/simd_platform.o
endif

#------------------------------------ Manual Download ---------------------------------------------------------------------------
ifneq ($(wildcard brieflz/.),)
PLG_FLAGS+=-D_BRIEFLZ
CFLAGS+=-Ibrieflz/include
OB+=$(call obj,brieflz/src/brieflz.o brieflz/src/depack.o)
endif

ifneq ($(wildcard chameleon/.),)
PLG_FLAGS+=-D_CHAMELEON
OB+=$(call obj,chameleon/chameleon.o)
endif

ifneq ($(wildcard CSC/.),)
PLG_FLAGS+=-D_CSC
OB+=$(call obj,CSC/src/libcsc/csc_analyzer.o CSC/src/libcsc/csc_coder.o CSC/src/libcsc/csc_dec.o CSC/src/libcsc/csc_default_alloc.o CSC/src/libcsc/csc_enc.o CSC/src/libcsc/csc_encoder_main.o CSC/src/libcsc/csc_filters.o CSC/src/libcsc/csc_lz.o CSC/src/libcsc/csc_memio.o \
	CSC/src/libcsc/csc_mf.o CSC/src/libcsc/csc_model.o CSC/src/libcsc/csc_profiler.o)
endif

ifneq ($(wildcard density_c/.),)
PLG_FLAGS+=-D_DENSITY
OB+=$(call obj,density/src/buffers/buffer.o density/src/algorithms/algorithms.o density/src/algorithms/dictionaries.o density/src/structure/header.o density/src/globals.o density/src/buffers/buffer.o \
	density/src/algorithms/chameleon/core/chameleon_decode.o density/src/algorithms/chameleon/core/chameleon_encode.o \
	density/src/algorithms/lion/core/lion_decode.o density/src/algorithms/lion/core/lion_encode.o density/src/algorithms/lion/forms/lion_form_model.o \
	density/src/algorithms/cheetah/core/cheetah_decode.o density/src/algorithms/cheetah/core/cheetah_encode.o)
endif

ifneq ($(wildcard doboz/.),)
PLG_FLAGS+=-D_DOBOZ
OB+=$(call obj,doboz/Source/Doboz/Compressor.o doboz/Source/Doboz/Decompressor.o doboz/Source/Doboz/Dictionary.o)
endif

ifneq ($(wildcard fast-lzma2/.),)
ifneq ($(FLZMA), 0) 
PLG_FLAGS+=-D_FLZMA2
FLZMA2_SRCS := $(wildcard fast-lzma2/*.c) 
FLZMA2_SRCS := $(filter-out %/xxhash.c, $(FLZMA2_SRCS))
FLZMA2_OBJS := $(call obj,$(FLZMA2_SRCS))
OB += $(FLZMA2_OBJS)
endif
endif

ifneq ($(wildcard FastLZ/.),)
PLG_FLAGS+=-D_FASTLZ
OB+=$(call obj,FastLZ/fastlz.o)
endif

# FluidCompressor: one C translation unit (fluid_codec.c includes the codec); -fwrapv is required, its integer laws assume
# 32-bit two's-complement wraparound
ifneq ($(wildcard fluidcompressor/.),)
PLG_FLAGS+=-D_FLUID
FLUID_SRC := fluidcompressor/src
$(BUILD)/$(FLUID_SRC)/fluid_codec.o: $(FLUID_SRC)/fluid_codec.c $(wildcard $(FLUID_SRC)/codec/*.c $(FLUID_SRC)/codec/*.h)
	@mkdir -p $(dir $@)
	$(CC) -O2 -std=gnu11 -fwrapv -w -DLOOP_LAW -DSHZX_NO_MAIN -I$(FLUID_SRC) -I$(FLUID_SRC)/codec -c $< -o $@
OB += $(BUILD)/$(FLUID_SRC)/fluid_codec.o
endif

ifneq ($(wildcard gipfeli/.),)
PLG_FLAGS+=-D_GIPFELI
OB+=$(call obj,gipfeli/lz77.o gipfeli/entropy.o gipfeli/entropy_code_builder.o gipfeli/decompress.o gipfeli/gipfeli-internal.o)
endif

ifneq ($(wildcard liblzf/.),)
PLG_FLAGS+=-D_LIBLZF
OB+=$(call obj,liblzf/lzf_c.o liblzf/lzf_c_best.o liblzf/lzf_d.o)
endif

ifneq ($(wildcard liblzg/.),)
PLG_FLAGS+=-D_LIBLZG
OB+=$(call obj,liblzg/src/lib/encode.o liblzg/src/lib/decode.o liblzg/src/lib/checksum.o)
endif

ifneq ($(wildcard libzling/.),)
PLG_FLAGS+=-D_LIBZLING
# Disabled : compile error in gcc 7.2
#OB+=libzling/src/libzling.o libzling/src/libzling_huffman.o libzling/src/libzling_utils.o libzling/src/libzling_lz.o libzling_/libzling_utils_mem.o
endif

ifneq ($(wildcard lz4ultra/.),)
PLG_FLAGS+=-D_LZ4ULTRA -Ilz4ultra/src -Ilz4ultra/src/libdivsufsort/include
OB+=$(call obj,lz4ultra/src/shrink_inmem.o lz4ultra/src/expand_inmem.o lz4ultra/src/shrink_block.o lz4ultra/src/expand_block.o lz4ultra/src/shrink_context.o lz4ultra/src/matchfinder.o lz4ultra/src/frame.o)
ifeq ($(DIVSORT), 1)
else
OB+=$(call obj,lz4ultra/src/libdivsufsort/lib/divsufsort.o lz4ultra/src/libdivsufsort/lib/sssort.o lz4ultra/src/libdivsufsort/lib/trsort.o)
DIVSORT=1
endif
endif

ifneq ($(wildcard lzjody/.),)
PLG_FLAGS+=-D_LZJODY
OB+=$(call obj,lzjody/lzjody.o lzjody/byteplane_xfrm.o)
endif

ifneq ($(wildcard lzoma_/.),)
PLG_FLAGS+=-D_LZOMA
OB+=$(call obj,lzoma_/pack.o lzoma_/unpack.o lzoma_/divsufsort.o)
endif

ifneq ($(wildcard pithy/.),)
PLG_FLAGS+=-D_PITHY
$(BUILD)/pithy/pithy.o: pithy/pithy.c
	@mkdir -p $(dir $@)
	$(CC) -O2 $(MARCH) $(CFLAGS)  $< -c -o $@
OB+=$(BUILD)/pithy/pithy.o
endif

ifneq ($(wildcard shoco/.),)
PLG_FLAGS+=-D_SHOCO
OB+=$(call obj,shoco/shoco.o)
endif

ifneq ($(wildcard shrinker/.),)
PLG_FLAGS+=-D_SHRINKER
$(BUILD)/shrinker/shrinker.o: shrinker/shrinker.c
	@mkdir -p $(dir $@)
	$(CC) -O2 $(MARCH) $(CFLAGS) $< -c -o $@
OB+=$(call obj,shrinker/Shrinker.o)
endif

ifneq ($(wildcard smaz/.),)
PLG_FLAGS+=-D_SMAZ
OB+=$(call obj,smaz/smaz.o)
endif

ifneq ($(if $(wildcard snappy-c/.),$(if $(filter 0,$(SNAPPY_C)),,1)),)
PLG_FLAGS+=-D_SNAPPY_C
OB+=$(call obj,snappy-c/snappy.o snappy-c/util.o)
endif

ifdef SMALLZ4
PLG_FLAGS+=-DSMALLZ4
endif

ifneq ($(wildcard tcobs/.),)
PLG_FLAGS+=-D_TCOBS -Drestrict=__restrict
OB+=$(call obj,tcobs/v2/tcobsEncode.o tcobs/v2/tcobsDecode.o)
endif

ifneq ($(wildcard Unishox2/.),)
PLG_FLAGS+=-D_UNISHOX2
OB+=$(call obj,Unishox2/unishox2.o turbobench_/unishox.o)
CXXFLAGS+=-Imarisa-trie/include
OB+=$(call obj,Unishox2/Unishox3_Alpha/unishox3.o)
endif

ifneq ($(wildcard xpack/.),)
PLG_FLAGS+=-D_XPACK
# O2 instead of O3 because of error gcc 7
$(BUILD)/xpack/lib/xpack_common.o: xpack/lib/xpack_common.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -Ixpack/common -Ixpack $(MARCH) $(CFLAGS) $< -c -o $@

$(BUILD)/xpack/lib/xpack_compress.o: xpack/lib/xpack_compress.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -Ixpack/common -Ixpack $(MARCH) $(CFLAGS) $< -c -o $@

$(BUILD)/xpack/lib/xpack_decompress.o: xpack/lib/xpack_decompress.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -Ixpack/common -Ixpack $(MARCH) $(CFLAGS) $< -c -o $@

$(BUILD)/xpack/lib/x86_cpu_features.o: xpack/lib/x86_cpu_features.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -Ixpack/common -Ixpack $(MARCH) $(CFLAGS) $< -c -o $@

OB+=$(BUILD)/xpack/lib/xpack_common.o $(BUILD)/xpack/lib/xpack_compress.o $(BUILD)/xpack/lib/xpack_decompress.o $(BUILD)/xpack/lib/x86_cpu_features.o
endif

ifneq ($(wildcard wlfz/.),)
PLG_FLAGS+=-D_WFLZ
$(BUILD)/wflz/wfLZ.o: wflz/wfLZ.c
	@mkdir -p $(dir $@)
	$(CC) -O2 $(MARCH) $(CFLAGS) $< -c -o $@
OB+=$(BUILD)/wflz/wfLZ.o
endif

ifneq ($(wildcard yappy/.),)
PLG_FLAGS+=-D_YAPPY
OB+=$(call obj,yappy/yappy.o)
endif

ifneq ($(wildcard Behemoth-Rank-Coding/.),)
PLG_FLAGS+=-D_BRC
OB+=$(call obj,Behemoth-Rank-Coding/brc.o)
endif

#----------------------- GPL -------------------------
ifneq ($(wildcard Compression-Research/.),)
PLG_FLAGS+=-D_CRES
CR_DIR := Compression-Research
CR_SRCS := $(wildcard $(CR_DIR)/algo_lzp/*.cpp) 
OB+=$(call obj,$(CR_SRCS))
endif

ifneq ($(wildcard lzmat/.),)
PLG_FLAGS+=-DLZMAT
$(BUILD)/lzmat/lzmat_dec.o: lzmat/lzmat_dec.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -D"__int64=long long" $(MARCH) $(CFLAGS) $< -c -o $@
$(BUILD)/lzmat/lzmat_enc.o: lzmat/lzmat_enc.c
	@mkdir -p $(dir $@)
	$(CC) -O2 -D"__int64=long long" $(MARCH) $(CFLAGS) $< -c -o $@

OB+=$(BUILD)/lzmat/lzmat_enc.o $(BUILD)/lzmat/lzmat_dec.o
endif

ifneq ($(wildcard tornado/.),)
PLG_FLAGS+=-D_TORNADO
$(BUILD)/tornado_/tormem.o: tornado_/tormem.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O3 $(TORDEF) -D__x86_$(ARCH)__ -DFREEARC_$(ARCH)BIT -pipe -fforce-addr -fno-exceptions -fno-rtti -c tornado_/tormem.cpp -o $@
ifeq ($(OS), Linux)
TORDEF=-DFREEARC_UNIX -DFREEARC_INTEL_BYTE_ORDER
else
TORDEF=-DFREEARC_WIN -DFREEARC_INTEL_BYTE_ORDER -D_UNICODE -DUNICODE
endif
OB+=$(BUILD)/tornado_/tormem.o
endif

ifneq ($(if $(wildcard ms-compress/.),$(if $(filter 0,$(MS_COMPRESS)),,1)),)
PLG_FLAGS+=-D_MSCOMPRESS
OB+=$(call obj,ms-compress/src/mscomp.o ms-compress/src/lznt1_compress.o ms-compress/src/lznt1_decompress.o ms-compress/src/xpress_compress.o ms-compress/src/xpress_decompress.o ms-compress/src/xpress_huff_compress.o ms-compress/src/xpress_huff_decompress.o)
endif

ifneq ($(wildcard mwlz_c/.),)
PLG_FLAGS+=-D_MWLZ
OB+=$(call obj,mwlz_c/mwlz.o)
endif

MWLZ_LIB := 
ifneq ($(wildcard mwlz_rust/.),)
HAVE_CARGO := $(shell command -v cargo >/dev/null 2>&1 && echo 1 || echo 0)
ifeq ($(HAVE_CARGO),1)
PLG_FLAGS+=-D_MWLZ
MWLZ_DIR := mwlz
MWLZ_BDIR := $(BUILD)/$(MWLZ_DIR)
MWLZ_SRCS := $(shell find $(MWLZ_DIR)/src -type f -name '*.rs' -o -name '*.toml' )
MWLZ_LIB := $(MWLZ_BDIR)/release/libmwlz.a 
#  LDFLAGS += -L$(MWLZ_DIR)target/release -lpulsar -ldl -lpthread -lm
$(MWLZ_LIB): $(MWLZ_SRCS)
	mkdir -p $(MWLZ_BDIR) 
	cargo rustc --manifest-path $(MWLZ_DIR)/Cargo.toml --lib --crate-type=staticlib --release --target-dir $(MWLZ_BDIR) -- --print=native-static-libs
LIBS += $(MWLZ_LIB)
else
  $(info Cargo not found – skipping mwlz build)
endif
endif

ifneq ($(wildcard NZ1/.),)
PLG_FLAGS+=-D_NZ1
ifeq ($(ARCH),x86_64)
NZ1_FLAGS = $(_AVX2)
else ifeq ($(ARCH),aarch64)
NZ1_FLAGS = $(_SSE)
endif
$(BUILD)/NZ1/nz1.o: NZ1/nz1.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(NZ1_FLAGS) $(CFLAGS) $< -c -o $@
OB += $(BUILD)/NZ1/nz1.o
endif

ifneq ($(wildcard quicklz/.),)
PLG_FLAGS+=-D_QUICKLZ
OB+=$(call obj,turbobench_/quicklz/quicklz1.o turbobench_/quicklz/quicklz2.o turbobench_/quicklz/quicklz3.o)
endif

ifneq ($(wildcard pysap/.),)
PLG_FLAGS+=-D_PYSAP
OB+=$(call obj,pysap/pysapcompress/vpa105CsObjInt.o pysap/pysapcompress/vpa106cslzc.o pysap/pysapcompress/vpa107cslzh.o pysap/pysapcompress/vpa108csulzh.o)
endif
#--------------------------------------------------------------------
OB+=$(BUILD)/plugin.o

$(BUILD)/plugin.o: plugin.cc | $(LIBS) 
	@mkdir -p $(dir $@)
	$(CXL) -O3 $(MARCH) $(PLG_FLAGS) $(CXXFLAGS) -std=c++23  $< -c -o $@

$(BUILD)/turbobench.o: turbobench.c | $(LIBS) 
	@mkdir -p $(dir $@)
	$(CC) -O2 $(MARCH) $(CFLAGS) $< -c -o $@

turbobench: $(OB) $(BUILD)/turbobench.o $(BUILD)/plugin.o $(BUILD)/turbobench_/cpu.o $(LIBS)
	$(CXL) $(filter-out $(LIBS),$^) $(LIBS) $(LDFLAGS) -o turbobench

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) -O3 $(MARCH) $(CFLAGS) $< -c -o $@

$(BUILD)/%.o: %.cc
	@mkdir -p $(dir $@)
	$(CXX) -O3 $(MARCH) $(CXXFLAGS)  $< -c -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) -O3 $(MARCH) $(CXXFLAGS) $< -c -o $@

$(BUILD)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) -O3 $(MARCH) $(CFLAGS) $< -c -o $@


ifeq ($(OS),Windows)
clean:
	rmdir /S /Q $(BUILD)
	del /S *~
	del /S *.exe
else
clean:
	rm -rf $(BUILD)
	find . -name "turbobench" -type f -delete
	find . -name "*.o" -type f -delete
	find . -name "*~" -type f -delete
	find . -name "core" -type f -delete

cleana:
	rm -rf $(BUILD)
	find . -name "turbobench" -type f -delete
	find . -name "*.o" -type f -delete
	find . -name "*~" -type f -delete
	find . -name "core" -type f -delete
	rm -rf --interactive=never .git
	rm -rf pysap/docs
	rm -rf brotli/tests
	rm -rf brotli/java
	rm -rf brotli/research
	rm -rf isa-l/erasure_code
	rm -rf isa-l/crc
	rm -rf lzma/bin
	rm -rf lzma/CPP
	rm -rf snappy/testdata
	rm -rf zstd/contrib
	rm -rf zstd/lib/legacy
	rm -rf zstd/tests
	rm -rf zstd/doc
	rm -rf zlib/contrib
endif
#~/TurboBench/scripts/enhance_bench_md.sh benchmark.md --benchmark

