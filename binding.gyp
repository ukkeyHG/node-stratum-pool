{
    "targets": [
        {
            "target_name": "stratum_hashing",
            "sources": [
                "native/addon.cc",
                "native/yespower/yespower.c",
                "native/yespower/yespower-opt.c",
                "native/ghostrider/src/hash_ghostrider.cpp",
                "native/ghostrider/src/crypto/x11/aes.cpp",
                "native/ghostrider/src/crypto/x11/blake.c",
                "native/ghostrider/src/crypto/x11/bmw.c",
                "native/ghostrider/src/crypto/x11/cubehash.c",
                "native/ghostrider/src/crypto/x11/dispatch.cpp",
                "native/ghostrider/src/crypto/x11/echo.cpp",
                "native/ghostrider/src/crypto/x11/groestl.c",
                "native/ghostrider/src/crypto/x11/jh.c",
                "native/ghostrider/src/crypto/x11/keccak.c",
                "native/ghostrider/src/crypto/x11/luffa.c",
                "native/ghostrider/src/crypto/x11/shavite.cpp",
                "native/ghostrider/src/crypto/x11/simd.c",
                "native/ghostrider/src/crypto/x11/skein.c",
                "native/ghostrider/src/crypto/ghostrider/sph_fugue.c",
                "native/ghostrider/src/crypto/ghostrider/sph_hamsi.c",
                "native/ghostrider/src/crypto/ghostrider/sph_shabal.c",
                "native/ghostrider/src/crypto/ghostrider/sph_whirlpool.c",
                "native/ghostrider/src/cryptonote/aesb.c",
                "native/ghostrider/src/cryptonote/c_blake256.c",
                "native/ghostrider/src/cryptonote/c_groestl.c",
                "native/ghostrider/src/cryptonote/c_jh.c",
                "native/ghostrider/src/cryptonote/c_keccak.c",
                "native/ghostrider/src/cryptonote/c_skein.c",
                "native/ghostrider/src/cryptonote/hash-ops.c",
                "native/ghostrider/src/cryptonote/oaes_lib.c",
                "native/ghostrider/src/cryptonote/slow-hash.c",
                "native/ghostrider/src/crypto/sha256.cpp",
                "native/ghostrider/src/crypto/sha256_sse4.cpp",
                "native/ghostrider/src/uint256.cpp",
                "native/ghostrider/src/util/strencodings.cpp"
            ],
            "include_dirs": [
                "native/ghostrider/src",
                "native/ghostrider/src/crypto/ghostrider",
                "native/yespower"
            ],
            "cflags": [
                "-O2",
                "-fno-strict-aliasing"
            ],
            "cflags_cc": [
                "-O2",
                "-std=c++20",
                "-fno-strict-aliasing"
            ],
            "cflags_cc!": [
                "-fno-exceptions"
            ]
        }
    ]
}
