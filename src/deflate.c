//   ____  __   __        ______        __
//  / __ \/ /__/ /__ ___ /_  __/__ ____/ /
// / /_/ / / _  / -_|_-<_ / / / -_) __/ _ \
// \____/_/\_,_/\__/___(@)_/  \__/\__/_// /
//  ~~~ oldes.huhuman at gmail.com ~~~ /_/
//
// Project: Rebol/Deflate extension
// SPDX-License-Identifier: MIT
// ===========================================================================
// Entry points for the Rebol/Deflate extension module.
//
//   REB_EXT defined ... standalone deflate-x64.rebx
//   REB_EXT absent .... compiled into the host
//
// One-time setup lives in Deflate_Init(), called from the generated `_init`
// command when the module body evaluates - not from the entry points, so
// that `Options: [delay]` can postpone it until the module is imported.
//
// The entry points themselves (RX_Init, RX_Quit, RX_Abi, RX_Call of the
// library build, OS_Init_Ext_Deflate of the embedded one) are generated into
// gen-deflate.c.
//

#include "gen-deflate.h"


// Registers the "deflate", "gzip" and "zlib" de/compression methods.
// Runs when the module body evaluates, so it happens at the same point in
// both build modes - and only on first import under `delay`.
//
// Returns plain TRUE/FALSE, NOT an RXR_* code: RXR_FALSE is 3, which is
// truthy in C. The generated handler raises an error on FALSE, so the import fails.
int Deflate_Init(void) {
	RL_REGISTER_COMPRESS_METHOD(cb_cast("deflate"), CompressDeflate, DecompressDeflate);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("gzip"),    CompressGzip,    DecompressGzip);
	RL_REGISTER_COMPRESS_METHOD(cb_cast("zlib"),    CompressZlib,    DecompressZlib);
	return TRUE;
}