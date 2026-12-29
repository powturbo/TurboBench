## TurboBench:Compressor Benchmark
[![Build ubuntu](https://github.com/powturbo/TurboBench/actions/workflows/build.yml/badge.svg)](https://github.com/powturbo/TurboBench/actions/workflows/build.yml)

<p align="center">
  <img
    alt="TurboBench Logo" src="turbobench_/TurboBench.jpeg"
    width="400px"
  >
</p>

# TurboBench: The Ultimate Data Compression Benchmark

**100+ Codecs. The Powerhouse in a Single Executable** — *The Compression Lie Detector*

Tired of misleading benchmarks with I/O overhead, cache effects, and CPU throttling? **TurboBench** delivers **high-precision, zero-overhead results** you can actually trust.

## Why TurboBench Stands Out

- **The only benchmark** that includes **LzTurbo** alongside **100+** popular, latest, and fastest compressors (LZ77, Rolz, BWT, Context Mixing, Entropy Coders, and more).
- **100% in-memory** testing — no disk I/O to skew your results.
- Supports **multiple files**, recursive directories, and smart concatenation of small files into multiblock tests.
- Built to avoid common pitfalls like cache scenarios and throttling found in other tools.
- Unlock peak performance — TurboBench reduces **throttling** by intelligently controlling the **CPU frequency**
- Automatic sorting, updating, and merging of result files.
- A **nightly github [release](https://github.com/powturbo/TurboBench/releases) and [benchmarks](https://github.com/powturbo/TurboBench/blob/master/turbobench_/benchmark.md)** are created automatically whenever submodules change.
- Creates a separate result file (file@SET.tbb) for each compressor set 
- TurboBench rank aggregation crowns the top compression libraries with 🥇 🏆 👑 — see who's king!

## Broad Platform Support

**Linux** (amd/intel, ARM, RISC-V, PowerPC, s390x, loongson), **macOS** (Apple M1–M5), and **Windows** (MSYS2, MinGW, Visual C++).

## Rich, Ready-to-Use Outputs

- Text, HTML, CSV, Markdown.
- :sparkles: **Transfer speed sheets** for real-world scenarios: GPRS, 2G/3G/4G/5G, DSL, Network, HDD, SSD, RAM.
- :+1: **HTML plots**: Speedup + Speed/Ratio.
- :new:2026.07 :+1: **SVG Bar & Scatter Charts** for Compression, Decompression, and Ratio.
- Built-in **peak memory usage** reporting (compression + decompression) in HTML output.

**All-in-one executable** — no Python, no extra graphic libraries, zero dependencies, zero installers, zero configuration, no hassle. Just download, run, and benchmark.

**Perfect for developers, researchers, and performance enthusiasts** who demand accurate, apples-to-apples comparisons.

---
**TurboBench** — Precision you can rely on. The gold standard for compression benchmarking. 🚀

**Try it now:**
  - Build or Download turbobench from [releases](https://github.com/powturbo/TurboBench/releases)
  + List all plugins + version: "./turbobench -l2"<br />
  + List all compiled codecs: "./turbobench -l1"<br />
  + type "./turbobench -h" for help

### Benchmark:
- [Compression Benchmark](https://github.com/powturbo/TurboBench/blob/master/turbobench_/benchmark.md)
- [Micro Benchmark - constrained systems](https://github.com/powturbo/TurboBench/blob/master/turbobench_/micro.md)

### TurboBench vs LzBench

| Feature                                              | TurboBench | Lzbench |
|------------------------------------------------------|:----------:|:-------:|
|**Benchmark**|||
| Large number of codecs (isa-l/zlib-ng/blosc,...)| ✅         |  ⚠️  |
| Control throttling via CPU frequency                 | ✅         | ❌      |
| Automatic sorting, updating & merging of result files| ✅         | ❌      |
| In-place progress display (compression/decompression speed) | ✅    | ❌      |
| Separate results for each compressor set             | ✅         | ❌      |
|**Data Handling**|||
| Concatenation of small files into one multiblock file| ✅         | ❌      |
| Independent compression of many small files| ✅         | ❌      |
| Multiple files & recursive directories               | ✅         | ✅      |
| Support for very large files (multi-GB)| ✅         | ⚠️      |
| Dictionary support  | ✅         |  ❌        |
| Codec parameter support  | ✅         |  ❌        |
|**Metrics**|||
| Rank aggregation & score with medals                 | ✅         | ❌      |
| Pareto-front visualization          | ✅         | ❌      |
| Multiple output formats (HTML, Markdown, CSV, encode.su)| ✅         | ⚠️   |
| SVG bar & scatter images                             | ✅         | ❌      |
| Transfer-speed sheets (GPRS → 5G, HDD, SSD, RAM,...) | ✅         | ❌      |
| Peak memory/Stack usage (compress + decompress)      | ✅         | ❌      |
|**Codec & Configuration Coverage**|||
| Cross-platform support (x86, ARM, RISC-V, PowerPC…)   | ✅         | ⚠️      |
| Submodule architecture with automatic codec update         | ✅         | ❌      |
| Use codecs’ built-in tools, matching original builds & optimizations  | ✅         | ❌       |
|**Advanced**|||
| Incremental benchmarking                             | ✅         | ❌      |
| Simple integration of new codecs  | ✅         |  ❌        |
| Nightly GitHub release w. executables                | ✅         | ❌      |

##### - Groups FASTEST,FAST,EFFICIENT,MAX,OPTIMAL,BWT:
  + test all fast compressors in the lz4, lzturbo, zlib class<br />
    (additional groups can be defined in the "turbobench.ini" file)

        ./turbobench -eFAST file

  + Some codecs can accept additional parameters (see option -l1 or file plugins.cc)
    (colon ':' as separator)

        ./turbobench -elzma,9mt2:d29:a1:fb273:mf=bt4:mc999:lc8:lp0:pb2 file

##### - Codecs:
  + individual codec test (output to screen & file.tbb)<br />

        ./turbobench -elzturbo,19,29,39/brotli,6/zlib,6 file

  + retest or test other compressors and merge the results to file.tbb<br />

        ./turbobench -eFAST/bzip2 file

  + creates a separate result file (file@SET.tbb) for each compressor set with the 'a' option<br />

        ./turbobench -eTURBO -aTURBO file   
        ./turbobench -eFAST  -aFAST file   
        ./turbobench -eturborc,1/pivco,0,1  -aec file   

##### - Print + Plot

   + Print result file + "transfer+decompression speedup" plot to (file.html -p2) for browsing, (file.md -p4) Markdown format

        ./turbobench -p2 -S2 file.tbb
        ./turbobench -p4 file.tbb

##### - Bar/Scatter charts
   + SVG files generated with the option -H
   
### Compile:

  		git clone --depth=1 --recursive https://github.com/powturbo/TurboBench.git
        cd TurboBench
  		make

### Environment:

###### OS/Compiler (32 + 64 bits):
- Windows: [MinGW-w64](https://sourceforge.net/projects/mingw-w64/) makefile 
- Linux amd/intel/risc-v: GNU GCC (>=4.6)
- Linux amd/intel/risc-v: Clang (>=3.2)
- Linux arm: aarch64
- Linux risc-v: riscv64
- MaxOS: XCode (>=9)
- PowerPC ppc64le
- IBM Z series s390x


### Codecs:
#### Compressor Lz77,Rolz,zpaq:
| Compressor | Added | Language | Comment |
|---|---|---|---|
| [LzTurbo](https://sites.google.com/site/powturbo) |  |c  |  |
| [axz](https://github.com/JoseIgnacioAragon/axz) |2026/12|c MT|lz  |
| [aceapex](https://github.com/yasha1971-coder/aceapex) |2026/10|c++/cuda MT|lz  |
| [AMD AOCL](https://github.com/amd/aocl-compression) | 2026/09 |c++ MT|tuned lz4,zstd,bzip2 for amd64  |
| [Blaris](https://github.com/lis05/blaris) |2026/11|c  |lz / Microcontrollers/memory-constrained  |
| [Blaze](https://github.com/BenGrenier8/Blaze) |  |c  |lz  |
| [BriefLz](https://github.com/jibsen/brieflz) |  |c  |lz  |
| [Brotli](https://github.com/google/brotli) |  |c  |lz+huffman  |
| [Chameleon](http://cbloomrants.blogspot.de/2015/03/03-25-15-my-chameleon.html) |  |c  |lz  |
| [CSC](https://github.com/fusiyuan2010/CSC) |  |c  |lz  |
| [Density](https://github.com/g1mv/density) | 2026/09 | rust |lz  |
| [Doboz](https://bitbucket.org/attila_afra) |  |c  |lz  |
| [FastLz](http://fastlz.org) |  |c  |lz  |
| [Fast-lzma](https://github.com/conor42/fast-lzma2) |  |c  |lz+range coder  |
| [Firetrail](https://github.com/VantorreWannes/firetrail) |  |zig  |lz  |
| [glza](https://github.com/kidq330/GLZA) |  |c  |lz+huffman  |
| [Glyd](https://github.com/surya-koritala/Glyd) | 2026/09 | rust MT|lz+huffman/tans  |
| [heatshrink](https://github.com/atomicobject/heatshrink) |  |c  |lz / Microcontrollers/memory-constrained|
| [Iguana](https://github.com/ClickHouse/iguana) | 2026/09 |c++  |Not reliable|
| [Intel(R) ISA-L](https://github.com/01org/isa-l) |  |c  |lz+huffman, zlib compatible|
| [kanzi](https://github.com/flanglet/kanzi-cpp) | 2026/07 |c++ MT|lz,bwt,paq|
| [KittenRed](https://github.com/FedNazar/KittenRed) | 2026/12 |c |lz|
| [lib](https://github.com/vurtun/lib) | 2026/09 |c  |  |
| [Libdeflate](https://github.com/ebiggers/libdeflate) |  |c  |lz+huffman, zlib  |
| [LibLZF](http://oldhome.schmorp.de/marc/liblzf.html) |  |c  |lz  |
| [LibLz](https://github.com/mbitsnbites/liblzg) |  |c  |lz  |
| [LibSLZ](https://github.com/wtarreau/libslz) |  |c  |lz+huffman, zlib |
| [Lz0](https://github.com/seb3773/lz0) |  |c  |lz  |
| [Lz4](https://github.com/Cyan4973/lz4) |  |c  |lz MT|
| [Lz4ultra](https://github.com/emmanuel-marty/lz4ultra) |  |c  |lz  |
| [lzjody](https://github.com/deep-soft/lzjody) |  |c  |lz |
| [lizard](https://github.com/inikep/lz5) |  |c  |lz+byte+huffman |
| [Lzfse](https://github.com/lzfse/lzfse) |  |c  |lz+tans  |
| [Lzham v1.1](https://github.com/richgel999/lzham_codec_devel) |  |c++  MT|lz+huffman  |
| [Lzlib](https://github.com/aonez/lzlib) | 2026/09 |c  |lz+range coder  |
| [Lzmat](https://github.com/nemequ/lzmat) |  |c  |lz  |
| [Lzma](http://7-zip.org) |  |c MT|lz+range coder |
| [Lzo](http://www.oberhumer.com/opensource/lzo) |  |c  |lz  |
| [Lzoma](https://github.com/alef78/lzoma) |  |c  |lz  |
| [lzraven](https://github.com/anat0m1a/liblzraven) | 2026/09 |c  |Apple's reimplementation|
| [LZSSE](https://github.com/ConorStokes/LZSSE) |  |c  |lz  |
| [LZSA](https://github.com/emmanuel-marty/lzsa) |  |c  |lz  |
| [mbrotli](https://github.com/Mnwa/mbrotli) | 2026/09 | rust |Brotli reimplementation|
| [Memlz](https://github.com/rrrlasse/memlz) | 2026/07 |c  |lz  |
| [Minlz](https://github.com/minio/minlz) | 2026/11 |go/asm |lz |
| [Minlz-rs](https://github.com/minio/minlz-rs) | 2026/12 |rust |lz |
| [Minlz-c](https://github.com/minio/minlz) | 2026/11 |c  |lz (Experimental C-gist)  |
| [Miniz](https://github.com/richgel999/miniz) |  |c  |lz+huffman  |
| [misa77](https://github.com/welcome-to-the-sunny-side/misa77) | 2026/07 |c++/asm|lz  |
| [ms-compress](https://github.com/coderforlife/ms-compress) |  |c++  |lz  |
| [mzip](https://github.com/Cranot/mzip) |2026/09  |c  |too slow|
| [mbrotli](https://github.com/M-Compressors/mzstd) | 2026/10 | rust |zstd reimplementation|
| [Oodle](http://www.radgametools.com/oodle.htm) |  |c++  |windows/linux/macos x86_64/arm64|
| [orz](https://github.com/richox/orz) | 2026/11 | rust |rolz|
| [Pithy](https://github.com/johnezang/pithy) |  |c  |lz  |
| [Quicklz](https://github.com/robottwo/quicklz) |  |c  |lz  |
| [sap](https://github.com/CoreSecurity/pysap) |  |c++|lz+huffman  |
| [shoco](https://github.com/Ed-von-Schleck/shoco) |  |c  |short strings|
| [Shrinker](https://code.google.com/p/data-shrinker) |  |c  |lz  |
| [Smallz4](https://github.com/stbrumme/smallz4) |  |c  |lz  |
| [smaz](https://github.com/antirez/smaz) |  |c  |short strings  |
| [Snappy](https://github.com/google/snappy) |  |c++ |lz  |
| [Snappy-c](https://github.com/andikleen/snappy-c) |  |c  |lz  |
| [structured-zstd](https://github.com/structured-world/structured-zstd) | 2026/11 | rust |zstd reimplementation|
| [Tamp](https://github.com/BrianPugh/tamp) | 2026/07 |c |lz Microcontrollers/memory-constrained |
| [Tinyuz](https://github.com/sisong/tinyuz) | 2026/11 |c |lz Microcontrollers/memory-constrained |
| [Tornado](http://freearc.org) |  |c++  |lz+huffman  |
| [Unishox](https://github.com/siara-cc/Unishox) |  |c  |short strings|
| [ultrazip](https://gitlab.com/ultrazip/ultrazip) |  |Rust | |
| [velo](https://github.com/davedx/velo) |2026/12  |c  |lz  |
| [wfLZ](https://github.com/ShaneWF/wflz) |  |c  |lz  |
| [wzip](https://github.com/icodywu/WZIP) |2026/10  |c  MT|wlz4:lz  wzip:lz+huffman  |
| [yalz77](https://github.com/ivan-tkatchev/yalz77) |  |c  |lz  |
| [yappy v2011]() |  |c  |lz  |
| [xpack](https://github.com/ebiggers/xpack) |  |  |lz+huffman  |
| [xz](https://github.com/tukaani-project/xz) | 2026/05 |c  |lz+range coder  |
| [zlib](http://zlib.net) |  |c  |lz+huffman, zlib  |
| [zlib cloudflare](https://github.com/cloudflare/zlib) |c  |  |lz+huffman  |
| [zlib-ng](https://github.com/Dead2/zlib-ng) |  |c  |lz+huffman, zlib  |
| [zlib-rs](https://github.com/trifectatechfoundation/zlib-rs) |2026/11  |rust  |lz+huffman, zlib |
| [zlib-turbo](https://github.com/icodywu/zlib-turbo) |  |c MT|lz+huffman |
| [zmash](https://github.com/ptweezy/zmash) |  |c  |lz+huffman, zlib|
| [zopfli](https://code.google.com/p/zopfli) |  |c  |lz+huffman, zlib  |
| [zstd](https://github.com/facebook/zstd) |  |c  MT|lz+huffman/tans  |
| [zxc](https://github.com/hellobertrand/zxc) | 2026/05 |c  MT|lz  |

#### BWT - Burrows–Wheeler transform:
| Compressor | Added | Language | Comment |
|---|---|---|---|
| [bcm](https://github.com/FS-make-simple/bcm) |2026/10 |c++ |  |
| [libbsc/bsc](https://github.com/IlyaGrebnov/libbsc) |  |c++ MT|  |
| [BwtSatan](https://github.com/powturbo/Turbo-Range-Coder) |2026/09 |c MT|  |
| [bz2-ng](https://github.com/tfenne/bz2-ng) |  |c  |bzip2 api-compatible|
| [bzip2](http://www.bzip.org/downloads.html) |  |c  |  |
| [bzip3](https://github.com/iczelia/bzip3) |  |c  |  |
| [kanzi bwt (level 5,6,7)](https://github.com/flanglet/kanzi-cpp) |2026/07  |c++ MT|  | 
| [Pulsar / rust](https://github.com/ceedot-rock/pulsar-best) |2026/09  |c  |very slow  | 

#### Context mixing
| [aceapex](https://github.com/yasha1971-coder/aceapex) |2026/10|c++/cuda MT|lz  |
| [fluidcompressor](https://github.com/devkancheti4-design/fluidcompressor) |2026/12 |c |  |
| [zpaq](https://github.com/zpaq/zpaq) |  |c++  |paq+range coder  |

#### Integer / Floating point:
| Compressor | Added | Language | Comment |
|---|---|---|---|
| [Blosc](https://github.com/Blosc/c-blosc2) |  |c MT|integer/fp 8-64  |
| [OpnZL](https://github.com/facebook/openzl) |2026/07  |c++  |i8-i64,u8-u64,csv,...  |
| [Pcodec](https://github.com/pcodec/pcodec) |2026/09  |rust  |i8-i64,u8-u64,f32,f64  | 

#### Entropy coder:

| Compressor | Added | Language | Comment |
| ---------- | ----- | -------- | ------- |
| Bitwise range coder |  |  |  |
| [TurboRC-Range Coder](https://github.com/powturbo/Turbo-Range-Coder) |  |c  |  |
| [Bitwise RC v2010](http://encode.su/threads/1153-Simple-binary-rangecoder-demo) |  |c  |  |
| [Bitwise vector RC v2012](http://encode.su/threads/1200-Vectorized-rangecoder) |  |c  |  |
| [AOMedia AV1 entropy coder](https://aomedia.googlesource.com/aom/+/master/aom_dsp/) |  |c  |  |
| [Daala entropy coder](https://github.com/xiph/daala) |  |c  |  |
| [FastAri v15-10](https://github.com/davidcatt/FastARI) |  |c  |  |
| Bytewise range coder |  |  |  |
| [TurboAC](https://sites.google.com/site/powturbo) |  |c  |  |
| [subotin range coder v2000](http://ezcodesample.com/ralpha/Subbotin.txt) |  |c  |  |
| [Fast AC v2006](http://www.cipr.rpi.edu/research/SPIHT/) |  |c  |  |
| [FQZ/PPMD Range Coder v15-03](http://encode.su/threads/2149-ao0ec-Bytewise-adaptive-order-0-entropy-coder) |  |c  |  |
| [PPMD Range Coder v15-03](http://encode.su/threads/2149-ao0ec-Bytewise-adaptive-order-0-entropy-coder) |  |c  |  |
| [rgc](https://github.com/mykola-ponomarenko-ua/rgc) |2026/11|c  |  |
| [sserangecoding](https://github.com/richgel999/sserangecoding) |  |c  |  |
| ABS: Asymmetric binary systems |  |  |  |
| [Fpaqc:Asymmetric Binary Coder v07-12](http://www.mattmahoney.net/dc/) |  |c++  |  |
| ANS: Asymmetric Numeral Systems |  |  |  |
| [TurboANX-ANS](https://sites.google.com/site/powturbo) |  |c  |  |
| [TurborANS](https://sites.google.com/site/powturbo) |  |c  |  |
| [Finite State Coder v15-05](https://github.com/skal65535/fsc) |  |c  |  |
| [Finite State Entropy v16-08](https://github.com/Cyan4973/FiniteStateEntropy) |  |c  |  |
| [Oodle tans](http://www.radgametools.com/oodle.htm)  |2026/09|c++  |windows/linux/macos|
| Huffman Coding |  |  |  |
| [TurboHF-Huffmann v1.3](https://sites.google.com/site/powturbo) |  |c  |  |
| [Tornado Huf v0.6a](http://freearc.org/Research.aspx) |  |c++  |  |
| [zlib Huffmann v1.2.8](https://github.com/Cyan4973/FiniteStateEntropy) |  |c  |  |
| [Fast HF v2006](http://www.cipr.rpi.edu/research/SPIHT/) |  |c  |  |
| [FPC](https://github.com/algorithm314/FPC) |  |c  |  |
| [FSE Huff](https://github.com/Cyan4973/FiniteStateEntropy) |  |c  |  |
| [Oodle huffman](http://www.radgametools.com/oodle.htm) |2026/09|c++  |windows/linux/macos|
| [Polar Codes v10-07](http://www.ezcodesample.com/prefixer/prefixer_article.html) |  |c  |  |
| [Pivco-Huffman](https://github.com/MarcinZukowski/pivco-huffman)  |2026.07  |c++  |  |

###### memcpy
| memcpy     | Added | Language | Comment |
| ---------- | ----- | -------- | ------- |
| [inline memcpy](https://github.com/powturbo/TurboBench) |  |c  |  |
| [library memcpy](https://github.com/powturbo/TurboBench) |  |c  |  |

#### Encoding:
| Compressor | Added | Language | Comment |
| ---------- | ----- | -------- | ------- |
| [TurboRLE](https://github.com/powturbo/TurboRLE) |  |c  | Turbo Run Length Encoding|
| [tcobs](https://github.com/rokath/tcobs) |  |c  |   short messages compression with COBS framing|
| [TurboBase64](https://github.com/powturbo/TurboBase64) |  |c  |  Turbo Base64 Encoding/Decoding|
| [fastbase64](https://github.com/lemire/fastbase64) |  |c  |  Base64 Encoding | 
| [base64](https://github.com/aklomp/base64) |  |c  |  Fast Base64 stream encoder/decoder | 

#### Transform:
| Compressor | Added | Language | Comment |
| ---------- | ----- | -------- | ------- |
| [bwt:libdivsufsort](https://github.com/y-256/libdivsufsort) |  |c  |  |
| [st: bsc schindler transform](https://github.com/IlyaGrebnov/libbsc) |  |c++|  |

# TurboBench Manual

## Usage
`turbobench [options] [file(s)]`

### General Options
* `-eS`  : `S` = compressors/groups separated by `/`. Levels can be specified after `,`. (e.g., `-ezlib,1/FAST`)
* `-b#s` : `#` = blocksize {`filesize`}, modifier 'K':KB 'k':KiB {'M':MB} 'm':MiB G:GB g:GiB. Ex. 1000 or 1000M 
* `-d#`  : `#` = log2 dictionary size: 15-30 {`blocksize`}. (Only brotli, lzham, lzlib, lzma, zstd)
* `-B#s` : `#` = max benchmark filesize {`1GB`} (e.g., `-B4G`)
* `-s#s` : `#` = min buffer size to duplicate & test small files (e.g., `-s50`)
* `-r`   : process directories recursively
* `-a#`  : Add category # to tbb filename. file.tbb -> file@#.tbb

**Size Modifiers (`s`):**
* `K, M, G` = 1,000, 1,000,000, 1,000,000,000
* `k, m, h` = 1024, 1MB, 1GB (default is `m`, e.g., `64k` or `64K`)

### Benchmark Options
* `-iX,Y` : Decompression/Compression iterations {`3`}. e.g. -i15,15
* `-t#` : `#` = min time in seconds per iteration {`1`}
* `-S#` : Sleep `#` min after 2 min processing (minimizing CPU throttling)
* `-K#t` : Max time limit for all benchmarks {`24h`}. `t` = `M`:millisecond, `s`:second, `m`:minute, `h`:hour. (e.g., `3h`)
* `-D` : No process real-time priority setting

### Check Options
* `-C#` : `#=0` compress only, `#=1` No check, `#=2` ignore errors, `#=3` exit on error, `#=4` abort on error
* `-f#` : check reading/writing outside bounds: `#=1` compress, `#=2` decompress, `#=3` both

### Output & Plotting Options
* `-v#`   `#` = verbosity 0..3 {`1`}
* `-RX,Y` Show/Reveal only when compression/decompression speed > `X/Y` MB/s

* `-Kstr` Rank Aggregation: str = combination of R/C/D = Ratio/Comp./Decomp. {RCD}
* `-kstr` `str` = Remark/Comment string
* `-U     print memory/stack usage
* `-l#`   `#=1` print all groups/plugins, `#=2` print all codecs
* `-S#`   Plot transfer speed: 
  * `#=1` Comp speedup
  * `#=2` Decomp speedup
  * `#=3` Comp 'MB/s'
  * `#=4` Decomp 'MB/s' 
  * `#=4` Comp+Decomp speedup
  * `#=5` Comp+Decomp 'MB/s'
* `-p#` : `#` = print format (`1`=text, `2`=html, `3`=htm, `4`=markdown, `5/6`=vBulletin, `7`=csv, `8`=tsv)
* `-Q#` : `#` = Plot window size (`0`: 1920x1080, `1`: 1600x900, `2`: 1280x720, `3`: 800x600) {`1`}
* `-g` : `-g` = no merge w/ old result 'file.tbb', `-gg` = process w/o output (use for fuzzing)
* `-o` : Print on standard output
* `-G` : Plot memcpy
* `-w` : Plot Speedup linear x-axis {`log`}
* `-z` : Plot Ratio/Speed logarithmic x-axis {`linear`}

### Multiblock/Join
* `-Moutput` : Step 1: Concatenate all input files into a single output file organized into multiple blocks 
* `-m` : Step 2: Process each block independently from the merged file created in Step 1
* `-N` : Text files character delimiter (e.g., `-N9` for newline, 1 block/line)

### Predefined Groups: (see turbobench.ini file)

### Examples
```bash
./turbobench enwik9 -eFAST/bzip2/lzma,5,9
./turbobench enwik9 -eFAST/OPTIMAL/bsc,0:e2 -i0
./turbobench eECODER -k"entropy coder test"
./turbobench enwik9 -elzma,9:fb273:lc2:lp2:t2
./turbobench enwik9 -eFAST -aFAST
```

### Codec parameters:
- Blosc (i.e. ./turbobench -eblosc-zstd,3:Bb:u8 )<br />
  b# : blocksize {auto}<br />
  B: Filter 0: bitshuffle<br />
  S: Filter 0: Shuffle<br />
  D: Filter 0: Byte delta<br />
  e: Filter 1: delta<br />
  d: Filter 1: Byte delta<br />
  s: Filter 1: Shuffle<br />
  u# : # = typesize [1 .. 256] number of bytes {u4}<br />
  t# : threads<br />

- Lz4:
  t# : threads<br />

Acknowledgements:
- [seb3773](https://github.com/seb3773) - Contribution enhancing the Markdown benchmark views (multi-sort pages + PNG charts)

Last update: 30 DEC 2026

