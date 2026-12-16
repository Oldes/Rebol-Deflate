Rebol [
	purpose: "Specification for the Rebol-Deflate CI workflow"
]

name: "Rebol-Deflate CI"
nest: %Rebol-Deflate.nest
on: [
	push pull_request [branches: [main]]
]
jobs: [
	windows [runs-on: windows-2022 arch: [x64 x86 arm64]]
	linux   [arch: [x64 x86]]
	macos   [arch: [x64 arm64] if-rule: manual]
]
steps: [
	install "32bit gcc" [gcc-multilib g++-multilib] only linux
	cache  @deflate
	lib    "Static Deflate library @ARCH@" %cmake-deflate-@ARCH@
	build  "Rebol/Deflate extension @ARCH@" %deflate-@ARCH@ %deflate-@OS@-@ARCH@.rebx
	test   %ci-test.r3 skip [windows-x86 windows-arm64 linux-x86]
	upload %*.rebx*
]
