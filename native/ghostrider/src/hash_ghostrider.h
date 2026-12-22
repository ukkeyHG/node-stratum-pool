// Copyright (c) 2026 The KotaX Core developers
// Based on Raptoreum Core's GhostRider PoW reference implementation.
// Distributed under the MIT software license, see the accompanying
// file COPYING or http://www.opensource.org/licenses/mit-license.php.

#ifndef KOTAX_HASH_GHOSTRIDER_H
#define KOTAX_HASH_GHOSTRIDER_H

#include <uint256.h>
#include <cstddef>

uint256 HashGhostRider(const char* data, size_t len, const uint256& prevBlockHash);

#ifdef __cplusplus
extern "C" {
#endif

/** C ABI wrapper for Python/Stratum bridge (extracts prevBlockHash from header bytes 4..35). */
int kotax_ghostrider_hash(const unsigned char* input, size_t len, unsigned char* output);

#ifdef __cplusplus
}
#endif

#endif // KOTAX_HASH_GHOSTRIDER_H
