// Copyright (c) 2020 The Raptoreum Core developers
// Copyright (c) 2026 The KotaX Core developers
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#include <hash_ghostrider.h>

#include <crypto/x11/sph_blake.h>
#include <crypto/x11/sph_bmw.h>
#include <crypto/x11/sph_cubehash.h>
#include <crypto/x11/sph_echo.h>
#include <crypto/x11/sph_groestl.h>
#include <crypto/x11/sph_jh.h>
#include <crypto/x11/sph_keccak.h>
#include <crypto/x11/sph_luffa.h>
#include <crypto/x11/sph_shavite.h>
#include <crypto/x11/sph_simd.h>
#include <crypto/x11/sph_skein.h>

#include <crypto/ghostrider/sph_fugue.h>
#include <crypto/ghostrider/sph_hamsi.h>
#include <crypto/ghostrider/sph_shabal.h>
#include <crypto/ghostrider/sph_whirlpool.h>

#include <cryptonote/slow-hash.h>

#include <cstring>
#include <vector>

namespace {

inline int GetNibble(const uint256& hash, int index)
{
    const unsigned char* m_data = hash.begin();
    index = 63 - index;
    if (index % 2 == 1) {
        return (m_data[index / 2] >> 4);
    }
    return (m_data[index / 2] & 0x0F);
}

std::vector<int> GetRandomIndexes(const uint256& prevBlockHash, std::vector<int> indexes)
{
    std::vector<int> groupIndexes;
    const unsigned int totalIndexes = static_cast<unsigned int>(indexes.size());
    groupIndexes.reserve(totalIndexes);
    unsigned int indexCount = 0;
    int i = 63;
    for (; i >= 0; --i) {
        unsigned int hashSelection = static_cast<unsigned int>(GetNibble(prevBlockHash, i));
        if (hashSelection >= totalIndexes) {
            hashSelection = hashSelection % totalIndexes;
        }
        int index = indexes[hashSelection];
        if (index >= 0) {
            groupIndexes.push_back(index);
            indexes[hashSelection] = -1;
            ++indexCount;
        }
        if (indexCount == totalIndexes) {
            break;
        }
    }
    if (i < 0 && indexCount < totalIndexes) {
        for (unsigned int j = 0; j < totalIndexes; ++j) {
            int index = indexes[j];
            if (index >= 0) {
                groupIndexes.push_back(index);
            }
        }
    }
    return groupIndexes;
}

void CoreHash(const void* toHash, uint512* hash, int lenToHash, int hashSelection)
{
    switch (hashSelection) {
    case 0: {
        sph_blake512_context ctx;
        sph_blake512_init(&ctx);
        sph_blake512(&ctx, toHash, lenToHash);
        sph_blake512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 1: {
        sph_bmw512_context ctx;
        sph_bmw512_init(&ctx);
        sph_bmw512(&ctx, toHash, lenToHash);
        sph_bmw512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 2: {
        sph_groestl512_context ctx;
        sph_groestl512_init(&ctx);
        sph_groestl512(&ctx, toHash, lenToHash);
        sph_groestl512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 3: {
        sph_jh512_context ctx;
        sph_jh512_init(&ctx);
        sph_jh512(&ctx, toHash, lenToHash);
        sph_jh512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 4: {
        sph_keccak512_context ctx;
        sph_keccak512_init(&ctx);
        sph_keccak512(&ctx, toHash, lenToHash);
        sph_keccak512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 5: {
        sph_skein512_context ctx;
        sph_skein512_init(&ctx);
        sph_skein512(&ctx, toHash, lenToHash);
        sph_skein512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 6: {
        sph_luffa512_context ctx;
        sph_luffa512_init(&ctx);
        sph_luffa512(&ctx, toHash, lenToHash);
        sph_luffa512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 7: {
        sph_cubehash512_context ctx;
        sph_cubehash512_init(&ctx);
        sph_cubehash512(&ctx, toHash, lenToHash);
        sph_cubehash512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 8: {
        sph_shavite512_context ctx;
        sph_shavite512_init(&ctx);
        sph_shavite512(&ctx, toHash, lenToHash);
        sph_shavite512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 9: {
        sph_simd512_context ctx;
        sph_simd512_init(&ctx);
        sph_simd512(&ctx, toHash, lenToHash);
        sph_simd512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 10: {
        sph_echo512_context ctx;
        sph_echo512_init(&ctx);
        sph_echo512(&ctx, toHash, lenToHash);
        sph_echo512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 11: {
        sph_hamsi512_context ctx;
        sph_hamsi512_init(&ctx);
        sph_hamsi512(&ctx, toHash, lenToHash);
        sph_hamsi512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 12: {
        sph_fugue512_context ctx;
        sph_fugue512_init(&ctx);
        sph_fugue512(&ctx, toHash, lenToHash);
        sph_fugue512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 13: {
        sph_shabal512_context ctx;
        sph_shabal512_init(&ctx);
        sph_shabal512(&ctx, toHash, lenToHash);
        sph_shabal512_close(&ctx, static_cast<void*>(hash));
        break;
    }
    case 14: {
        sph_whirlpool_context ctx;
        sph_whirlpool_init(&ctx);
        sph_whirlpool(&ctx, toHash, lenToHash);
        sph_whirlpool_close(&ctx, static_cast<void*>(hash));
        break;
    }
    default:
        break;
    }
}

void CnHash(uint512* toHash, uint512* hash, int lenToHash, int hashSelection)
{
    const char* input = reinterpret_cast<const char*>(toHash->begin());
    char* output = reinterpret_cast<char*>(hash->begin());

    switch (hashSelection) {
    case 0:
        crypto::cryptonight_dark_hash(input, output, lenToHash, 1);
        break;
    case 1:
        crypto::cryptonight_darklite_hash(input, output, lenToHash, 1);
        break;
    case 2:
        crypto::cryptonight_cnfast_hash(input, output, lenToHash, 1);
        break;
    case 3:
        crypto::cryptonight_cnlite_hash(input, output, lenToHash, 1);
        break;
    case 4:
        crypto::cryptonight_turtle_hash(input, output, lenToHash, 1);
        break;
    case 5:
        crypto::cryptonight_turtlelite_hash(input, output, lenToHash, 1);
        break;
    default:
        break;
    }
}

} // namespace

uint256 HashGhostRider(const char* data, size_t len, const uint256& prevBlockHash)
{
    static const unsigned char pblank[1] = {0};

    uint512 hash[18]; // zero-initialized (important: CN outputs 32 bytes into 64-byte slot)
    const std::vector<int> coreHashIndexes = GetRandomIndexes(
        prevBlockHash, {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14});
    const std::vector<int> randomCNs = GetRandomIndexes(
        prevBlockHash, {0, 1, 2, 3, 4, 5});

    for (int i = 0; i < 18; ++i) {
        const void* toHash;
        int lenToHash;
        if (i == 0) {
            toHash = (len == 0 ? static_cast<const void*>(pblank) : static_cast<const void*>(data));
            lenToHash = static_cast<int>(len);
        } else {
            toHash = static_cast<const void*>(&hash[i - 1]);
            lenToHash = 64;
        }
        int coreSelection = -1;
        int cnSelection = -1;
        if (i < 5) {
            coreSelection = coreHashIndexes[i];
        } else if (i == 5) {
            cnSelection = randomCNs[0];
        } else if (i < 11) {
            coreSelection = coreHashIndexes[i - 1];
        } else if (i == 11) {
            cnSelection = randomCNs[1];
        } else if (i < 17) {
            coreSelection = coreHashIndexes[i - 2];
        } else if (i == 17) {
            cnSelection = randomCNs[2];
        }

        if (coreSelection >= 0) {
            CoreHash(toHash, &hash[i], lenToHash, coreSelection);
        }
        if (cnSelection >= 0) {
            CnHash(&hash[i - 1], &hash[i], lenToHash, cnSelection);
        }
    }
    return hash[17].trim256();
}

extern "C" int kotax_ghostrider_hash(const unsigned char* input, size_t len, unsigned char* output)
{
    if (!input || !output || len < 36) {
        return -1;
    }
    uint256 prevBlockHash;
    std::memcpy(prevBlockHash.begin(), input + 4, 32);
    uint256 result = HashGhostRider(reinterpret_cast<const char*>(input), len, prevBlockHash);
    std::memcpy(output, result.begin(), 32);
    return 0;
}
