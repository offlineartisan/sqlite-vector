# Half-precision distance checks

Apache-2.0, no separate license in src/distance-avx2.c. No AI policy, PR template or prior discussion requirement found. The open RVV work touches another backend. Target main.

The AVX2 dispatch uses this code when the AVX-512 backend is unavailable. The scalar tails and the reduction order are unchanged. Compare the raw 16-bit magnitudes with each format's infinity value. An infinite operand mismatches precisely when the two bit patterns differ.

The Rattle kernel models one lane. Its contract checks the magnitude mask and equality predicate. The C test compares both native versions across lengths 1 through 33, each position, 121 special-value pairs and six functions. No proof covers the vector instructions. The SQL smoke test and all 1,482 AVX2 tests passed using make test SQLITE3=/usr/bin/sqlite3 and make unittest-simd AVX512_CFLAGS= EXPECT_BACKEND=AVX2 in a fresh build.
