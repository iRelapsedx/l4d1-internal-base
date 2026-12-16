#pragma once

//16x16 icons, one hex digit of coverage per pixel ('.' = empty, 'F' = solid).
//Drawn as plain rects so the menu doesn't depend on any texture files.
namespace MenuIcons
{
	constexpr int Size = 16;

	inline const char* const Skull[Size] = {
		".......11.......",
		"....3AEFFEA3....",
		"...8FFFFFFFF8...",
		"..7FFFFFFFFFF7..",
		".1FFFFFFFFFFFF1.",
		".6FFDAEFFEADFF6.",
		".9FD1.3FF3.1DF9.",
		".8FA...DD...AF8.",
		".5FE3.4FF4.3EF5.",
		"..DFFDFCCFDFFD..",
		"..3EFFF44FFFE3..",
		"...3DFFFFFFD3...",
		"....9FAEEAF9....",
		"....9F8DD8F9....",
		"....69588596....",
		"................"
	};

	inline const char* const Eye[Size] = {
		"................",
		"................",
		"................",
		"....28BDDB82....",
		"..19FEB99BEF91..",
		".1DD5..33..5DD1.",
		".C9...BFFB...9C.",
		"89...3FFFF3...98",
		"89...3FFFF3...98",
		".C9...BFFB...9C.",
		".1DD5..33..5DD1.",
		"..19FEB99BEF91..",
		"....28BDDB82....",
		"................",
		"................",
		"................"
	};

	inline const char* const Gear[Size] = {
		"......1441......",
		"......3FF3......",
		"..1B3.4FF4.3B1..",
		"..BFDDFFFFDDFB..",
		"..3DFFFFFFFFD3..",
		"...DFFE88EFFD...",
		"134FFE1..1EFF431",
		"4FFFF8....8FFFF4",
		"4FFFF8....8FFFF4",
		"134FFE1..1EFF431",
		"...DFFE88EFFD...",
		"..3DFFFFFFFFD3..",
		"..BFDDFFFFDDFB..",
		"..1B3.4FF4.3B1..",
		"......3FF3......",
		"......1441......"
	};

	inline const char* const Bolt[Size] = {
		"................",
		"........15......",
		"........B4......",
		".......9F2......",
		"......6FE.......",
		".....3FFB.......",
		"....2EFFD9999...",
		"....CFFFFFFF4...",
		"...9FFFFFFF7....",
		"..14444EFF9.....",
		"......1FFB......",
		"......5FD1......",
		"......8E2.......",
		"......C4........",
		".....16.........",
		"................"
	};

	inline const char* const Radar[Size] = {
		"......1331......",
		"....4BFFFFB4....",
		"...9FA4224AF9...",
		"..9E4...4714E9..",
		".4F4....8FE44F4.",
		".BA.....AFFE1AB.",
		"1F4.....CFFF74F1",
		"3F2.....DCA842F3",
		"3F2..3.......2F3",
		"1F4.6FA......4F1",
		".BA.5F8......AB.",
		".4F4........4F4.",
		"..9E4......4E9..",
		"...9FA4224AF9...",
		"....4BFFFFB4....",
		"......1331......"
	};

	inline const char* const Figure[Size] = {
		".......11.......",
		".....2BFFB2.....",
		".....CFFCDC.....",
		"....4FFF93F4....",
		"....6FFF9.F6....",
		"....3FFF97F3....",
		".....8FFEF8.....",
		"......5AA5......",
		"......3663......",
		"....5DFFFFD5....",
		"...7FFFFA4BF7...",
		"..4FFFFF9..8F4..",
		"..CFFFFF9...BC..",
		".3FFFFFF9...4F3.",
		".5FFFFFFFFFFFF5.",
		".14444444444441."
	};

	inline const char* const Sun[Size] = {
		".......33.......",
		".......BB.......",
		"..16...BB...61..",
		"..6F8..44..8F6..",
		"...8B1.11.1B8...",
		"....11AFFA11....",
		".....AFFFFA.....",
		"3BB41FFFFFF14BB3",
		"3BB41FFFFFF14BB3",
		".....AFFFFA.....",
		"....11AFFA11....",
		"...8B1.11.1B8...",
		"..6F8..44..8F6..",
		"..16...BB...61..",
		".......BB.......",
		".......33......."
	};

	inline const char* const Heart[Size] = {
		"................",
		"....12....21....",
		"..2CFFD55DFFC2..",
		"..DFFFFFFFFFFD..",
		".4FFFFFFFFFFFF4.",
		".8FFFFFFFFFFFF8.",
		".7FFFFFFFFFFFF7.",
		".4FFFFFFFFFFFF4.",
		"..DFFFFFFFFFFD..",
		"..5FFFFFFFFFF5..",
		"...AFFFFFFFFA...",
		"...1BFFFFFFB1...",
		".....9FFFF9.....",
		"......5EE5......",
		".......22.......",
		"................"
	};

	inline const char* const Palette[Size] = {
		"................",
		"......1331......",
		"....6CFFFFC6....",
		"..1CFFF75FFFC1..",
		".1DFFFF1.DFEFD1.",
		".8FF68FCBF7.AF8.",
		"1FFD..FFFF7.AFF1",
		"4FFF9BFFFFFEFFF4",
		"4FFFEFFFFFFFFFF4",
		"3FFC.6FFFD8BFFF3",
		".DFC.6FFF2..EFD.",
		".5FFEFFFF2..9F5.",
		"..8FFFFFFD85.4..",
		"...6EFFFFFFE3...",
		"....16ABBA61....",
		"................"
	};

	inline const char* const Keyboard[Size] = {
		"................",
		"................",
		"................",
		"..FFFFFFFFFFFF..",
		".FFFFFFFFFFFFFF.",
		".FF.F.F.F.F..FF.",
		".FFFFFFFFFFF.FF.",
		".FF.F.F.F.F..FF.",
		".FFFFFFFFFFFFFF.",
		".FFFF......FFFF.",
		".FFFFFFFFFFFFFF.",
		".FFFFFFFFFFFFFF.",
		"..FFFFFFFFFFFF..",
		"................",
		"................",
		"................"
	};

	inline const char* const People[Size] = {
		"................",
		"................",
		"......3993......",
		".....1EFFE1.....",
		"..4834FFFF4384..",
		".3FFE2FFFF2EFF3.",
		".4FFF15CC51FFF4.",
		"..AE8......8EA..",
		"................",
		"..22..5995..22..",
		".8FFBCFFFFCBFF8.",
		"5FFFFFFFFFFFFFF5",
		"699BFFFFFFFFB996",
		"................",
		"................",
		"................"
	};

	inline const char* const Check[Size] = {
		"................",
		"................",
		"................",
		"................",
		"...........8F4..",
		"..........7FF4..",
		".........5FF7...",
		"..193...4FF9....",
		"..6FE4.3EFA.....",
		"..1BFE6EFB1.....",
		"...1AFFFD1......",
		".....AFE2.......",
		"......62........",
		"................",
		"................",
		"................"
	};

	inline const char* const Dot[Size] = {
		"................",
		"................",
		".....7CFFC7.....",
		"...1CFFFFFFC1...",
		"...CFFFFFFFFC...",
		"..7FFFFFFFFFF7..",
		"..CFFFFFFFFFFC..",
		"..FFFFFFFFFFFF..",
		"..FFFFFFFFFFFF..",
		"..CFFFFFFFFFFC..",
		"..7FFFFFFFFFF7..",
		"...CFFFFFFFFC...",
		"...1CFFFFFFC1...",
		".....7CFFC7.....",
		"................",
		"................"
	};

	inline const char* const ChevronDown[Size] = {
		"................",
		"................",
		"................",
		"................",
		"................",
		"...67......76...",
		"...BF8....8FB...",
		"...1DF8..8FD1...",
		"....1DF88FD1....",
		".....1DFFD1.....",
		"......1CC1......",
		"................",
		"................",
		"................",
		"................",
		"................"
	};

	inline const char* const ChevronUp[Size] = {
		"................",
		"................",
		"................",
		"................",
		"................",
		"......1CC1......",
		".....1DFFD1.....",
		"....1DF88FD1....",
		"...1DF8..8FD1...",
		"...BF8....8FB...",
		"...67......76...",
		"................",
		"................",
		"................",
		"................",
		"................"
	};

	inline const char* const ChevronRight[Size] = {
		"................",
		"................",
		"................",
		".....6B1........",
		".....7FD1.......",
		"......8FD1......",
		".......8FD1.....",
		"........8FC.....",
		"........8FC.....",
		".......8FD1.....",
		"......8FD1......",
		".....7FD1.......",
		".....6B1........",
		"................",
		"................",
		"................"
	};
}