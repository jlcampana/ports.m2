// Los mapas del recompilador de las otras versiones de Dynamite Cop (m2dis analiza con la cobertura de tres
// partidas al azar de 15.000 frames, m2_script.py vs 1-3; sin -p ni -b: lo indirecto que no se vio va al intérprete).
// Solo direcciones, nada de la ROM.
extern const char MAP_2A_JAPAN[], MAP_2B_EXPORT[], MAP_2B_JAPAN[];
// 2A Japan (dyndeka2)
const char MAP_2A_JAPAN[] = R"MAP(# Mapa de código i960 para el recompilador (ports.m2, src/rec/i960_analyse.h):
# inicios de función, destinos de saltos/llamadas indirectas y llamadas que vuelven tras datos.
# Solo direcciones, nada de la ROM.
entry 000330
entry 0003a0
entry 0003e0
entry 000420
entry 000460
entry 0004a0
entry 0004e0
entry 000510
entry 000540
entry 0005c0
entry 0005f0
entry 0006b0
entry 000710
entry 000940
entry 000b00
entry 000b10
entry 000c50
entry 001310
entry 0014a0
entry 001500
entry 001660
entry 001680
entry 0017e0
entry 001810
entry 001940
entry 0019d0
entry 001af0
entry 001b40
entry 001b80
entry 001fa0
entry 0020c0
entry 0026e0
entry 0027b0
entry 002c10
entry 002cb0
entry 002e70
entry 002e90
entry 0032b0
entry 003450
entry 003760
entry 003890
entry 0038e0
entry 003910
entry 003970
entry 0039c0
entry 003aa0
entry 003c80
entry 004120
entry 004200
entry 004410
entry 0044a0
entry 004bd0
entry 004ce0
entry 0053f0
entry 005510
entry 007840
entry 007b90
entry 007e90
entry 007fc0
entry 008130
entry 0081d0
entry 008670
entry 008800
entry 0089b0
entry 008bb0
entry 008be0
entry 008df0
entry 008e50
entry 008eb0
entry 008f50
entry 0090f0
entry 009140
entry 009210
entry 009370
entry 009900
entry 0099b0
entry 009a20
entry 009a90
entry 009b80
entry 009d30
entry 009ed0
entry 009f40
entry 00a040
entry 00aa20
entry 00ab90
entry 00b7f0
entry 00c6b0
entry 00d790
entry 00dc50
entry 00e2f0
entry 00e9a0
entry 00ee50
entry 00eef0
entry 00f3a0
entry 00f8f0
entry 00fb70
entry 00ff70
entry 010080
entry 010100
entry 0101d0
entry 0102d0
entry 0103a0
entry 0104c0
entry 0105b0
entry 010620
entry 010700
entry 0107f0
entry 0109b0
entry 010a50
entry 010b20
entry 011b30
entry 0121f0
entry 0124a0
entry 013730
entry 013940
entry 013bc0
entry 013e30
entry 014090
entry 0142f0
entry 014480
entry 014690
entry 014c10
entry 014d80
entry 014e50
entry 014fd0
entry 015000
entry 015080
entry 015210
entry 016880
entry 0169e0
entry 016bc0
entry 017950
entry 017db0
entry 017fd0
entry 0184d0
entry 0187e0
entry 019350
entry 019600
entry 0197e0
entry 019bd0
entry 019cc0
entry 019dd0
entry 019f30
entry 01a1d0
entry 01a2b0
entry 01a480
entry 01a5d0
entry 01a6b0
entry 01ade0
entry 01afd0
entry 01b540
entry 01b550
entry 01b6d0
entry 01b750
entry 01b850
entry 01baa0
entry 01bb10
entry 01bb80
entry 01bbf0
entry 01bde0
entry 01bf60
entry 01c390
entry 01c3c0
entry 01c5f0
entry 01c6e0
entry 01c7c0
entry 01c810
entry 01c980
entry 01ca50
entry 01cab0
entry 01cb80
entry 01cd50
entry 01cec0
entry 01cf90
entry 01d080
entry 01d190
entry 01d2a0
entry 01d320
entry 01d3c0
entry 01d4b0
entry 01d5b0
entry 01d650
entry 01d6f0
entry 01d790
entry 01d7b0
entry 01d820
entry 01d850
entry 01d8d0
entry 01d920
entry 01dfd0
entry 01e120
entry 01e2e0
entry 01e320
entry 01e360
entry 01e680
entry 01e720
entry 01e890
entry 01e970
entry 01f0d0
entry 01f220
entry 01f370
entry 01f3e0
entry 01f4c0
entry 01f7d0
entry 01f870
entry 01f8e0
entry 01f9f0
entry 01fa90
entry 01fbd0
entry 020230
entry 020970
entry 020b00
entry 020da0
entry 020e20
entry 020ea0
entry 020f30
entry 020f80
entry 020ff0
entry 021090
entry 021110
entry 021210
entry 021280
entry 021320
entry 0213a0
entry 021410
entry 021540
entry 021560
entry 021620
entry 026390
entry 026480
entry 02b960
entry 02bb80
entry 02bc30
entry 02bcc0
entry 02bd90
entry 02e860
entry 02ea30
entry 02eec0
entry 02ef10
entry 02ef40
entry 02f120
entry 02f3c0
entry 02f430
entry 02f510
entry 02f7e0
entry 02fd40
entry 0306b0
entry 030710
entry 0307c0
entry 0308b0
entry 0318e0
entry 031980
entry 031a10
entry 031b20
entry 031ed0
entry 031f10
entry 0322a0
entry 033c90
entry 033df0
entry 0340f0
entry 0342a0
entry 034400
entry 0345d0
entry 034ec0
entry 034f90
entry 0352f0
entry 0355f0
entry 035960
entry 035f70
entry 036360
entry 0367c0
entry 042a70
entry 042b10
entry 042b70
entry 042db0
entry 043560
entry 043710
entry 043a50
entry 043fc0
entry 044040
entry 044130
entry 044400
entry 044860
entry 044970
entry 044c30
entry 044ef0
entry 045690
entry 0456e0
entry 045700
entry 045760
entry 0457f0
entry 045cd0
entry 045f30
entry 045f80
entry 046190
entry 046320
entry 047040
entry 0476d0
entry 047930
entry 0479f0
entry 047f30
entry 0484b0
entry 048550
entry 0488a0
entry 048bc0
entry 048d10
entry 048d50
entry 04bd70
entry 04bf00
entry 04bf20
entry 04bf60
entry 04bfc0
entry 04c030
entry 04c180
entry 04c200
entry 04c280
entry 04c430
entry 04c480
entry 04c4d0
entry 04c860
entry 04cd90
entry 04cda0
entry 04d190
entry 04d370
entry 04d450
entry 04d610
entry 04d8b0
entry 04d950
entry 04db10
entry 04df10
entry 04ef50
entry 04f0e0
entry 04f180
entry 04f220
entry 04f350
entry 04fe70
entry 050520
entry 050770
entry 050930
entry 050b80
entry 051040
entry 051260
entry 0512d0
entry 0516b0
entry 0518b0
entry 051980
entry 051ad0
entry 051cc0
entry 051e10
entry 051e70
entry 052040
entry 052200
entry 052470
entry 052610
entry 0526a0
entry 052710
entry 0527f0
entry 052a20
entry 052b70
entry 052d20
entry 052e10
entry 053020
entry 053320
entry 053440
entry 053630
entry 0537d0
entry 053a50
entry 0543e0
entry 0545f0
entry 054860
entry 055070
entry 0559b0
entry 055d50
entry 055fa0
entry 056240
entry 056470
entry 056890
entry 056e00
entry 0573a0
entry 057420
entry 057750
entry 057930
entry 0579d0
entry 057b90
entry 0580a0
entry 0587f0
entry 059000
entry 0590e0
entry 059210
entry 0597d0
entry 059a00
entry 059c10
entry 059d20
entry 059fe0
entry 05a0d0
entry 05a3d0
entry 05a6c0
entry 05a730
entry 05a7d0
entry 05a840
entry 05ae50
entry 05b5e0
entry 05b740
entry 05bb60
entry 05c190
entry 05c1f0
entry 05c490
entry 05c570
entry 05c7f0
entry 05c8a0
entry 05ca50
entry 05cc00
entry 05cd30
entry 05cea0
entry 05cf00
entry 05cf80
entry 05d0a0
entry 05d150
entry 05d180
entry 05d360
entry 05d440
entry 05d6a0
entry 05d750
entry 05d800
entry 05d8f0
entry 05d9e0
entry 05dae0
entry 05db40
entry 05dbe0
entry 05df70
entry 05e640
entry 05e6a0
entry 05e700
entry 05ea90
entry 05eb00
entry 05ebc0
entry 05ec00
entry 05ec20
entry 05ecb0
entry 05eef0
entry 05ef20
entry 05f0c0
entry 05f1b0
entry 05f2b0
entry 05f350
entry 05f410
entry 05f530
entry 05f7a0
entry 05f7c0
entry 05f810
entry 05f8e0
entry 05f930
entry 05f9b0
entry 05fae0
entry 05fb00
entry 05fc40
entry 05fd90
entry 05fdc0
entry 05fe50
entry 05fec0
entry 0601f0
entry 0603e0
entry 060670
entry 060940
entry 060cf0
entry 0610c0
entry 061150
entry 0611b0
entry 0611e0
entry 0612e0
entry 061380
entry 0613d0
entry 0614b0
entry 062120
entry 062230
entry 0622e0
entry 062510
entry 0625c0
entry 062690
entry 0628e0
entry 0629d0
entry 062a30
entry 062b10
entry 062bd0
entry 062cc0
entry 062e10
entry 062eb0
entry 062fe0
entry 0631e0
entry 063230
entry 063320
entry 0634e0
entry 063510
entry 063520
entry 063530
entry 063540
entry 063550
entry 063570
entry 0637b0
entry 0639b0
entry 0639e0
entry 063ac0
entry 063b00
entry 063e10
entry 063e40
entry 063e90
entry 063eb0
entry 063ed0
entry 063f00
entry 063f40
entry 063fb0
entry 064020
entry 064760
entry 0647c0
entry 064f10
entry 064f70
entry 0656c0
entry 065710
entry 065770
entry 0657a0
entry 065a90
entry 065ab0
entry 065ae0
entry 065b50
entry 065b80
entry 065d70
entry 065da0
entry 065e10
entry 065e40
entry 065ec0
entry 065f20
entry 065f80
entry 065fc0
entry 066000
entry 066040
entry 066140
entry 066220
entry 0662e0
entry 066440
entry 066490
entry 066520
entry 066560
entry 0666a0
entry 0666d0
entry 0667a0
entry 066800
entry 0668a0
entry 066960
entry 0669c0
entry 066a00
entry 066ac0
entry 066bb0
entry 066cc0
entry 066d30
entry 066d70
entry 066e90
entry 067030
entry 0671d0
entry 067340
entry 068400
entry 068780
entry 069a90
entry 069d50
entry 069ff0
entry 06a790
entry 06aab0
entry 06af70
entry 06b190
entry 06b4e0
entry 06b8f0
entry 06b920
entry 06bc30
entry 06bc90
entry 06bca0
entry 06bcb0
entry 06bcc0
entry 06ca80
entry 06cc20
entry 06d910
entry 06da00
entry 06dcf0
entry 06dfe0
entry 06e090
entry 06e140
entry 06e240
entry 06e320
entry 06e360
entry 06e3d0
entry 06e450
entry 06e5f0
entry 06e870
entry 06e910
entry 06ea20
entry 06ebb0
entry 06ee00
entry 06efc0
entry 06f8c0
entry 06f990
entry 06f9d0
entry 06ff50
entry 070100
entry 070170
entry 070270
entry 0706e0
entry 070800
entry 070c90
entry 070e30
entry 070ea0
entry 070f90
entry 071100
entry 071150
entry 0712f0
entry 071410
entry 0714c0
entry 071510
entry 071650
entry 071820
entry 071bb0
entry 071ca0
entry 071cd0
entry 071d80
entry 072110
entry 072220
entry 072330
entry 0727c0
entry 072c10
entry 072ca0
entry 072e40
entry 072e90
entry 072f30
entry 072fd0
entry 073420
entry 0734c0
entry 073660
entry 0737e0
entry 073810
entry 073820
entry 073860
entry 073870
entry 0738d0
entry 0738f0
entry 0739a0
entry 073b40
entry 073c00
entry 073c40
entry 073d90
entry 0744d0
entry 074550
entry 074620
entry 0746f0
entry 074920
entry 074a80
entry 0771b0
entry 077510
entry 077840
entry 077ca0
entry 0781f0
entry 0790f0
entry 079290
entry 079850
entry 079ad0
entry 079c60
entry 07a0f0
entry 07a290
entry 07a400
entry 07a680
entry 07a7e0
entry 07acc0
entry 07b1b0
entry 07b1d0
entry 07b550
entry 07b750
entry 07b820
entry 07b8a0
entry 07b8d0
entry 07b900
entry 07bae0
entry 07bc60
entry 07bdd0
entry 07c490
entry 07c750
entry 07ca00
entry 07cab0
entry 07cb90
entry 07cd30
entry 07d050
entry 07d3e0
entry 07d410
entry 07d440
entry 07d480
entry 07d4c0
entry 07d4f0
entry 07d760
entry 07da80
entry 07db70
entry 07dbd0
entry 07dc00
entry 07dd20
entry 07e310
entry 07e500
entry 07e600
entry 07e670
entry 07e7f0
entry 07e820
entry 07e890
entry 07e920
entry 07e990
entry 07ea30
entry 07f050
entry 07f070
entry 07f090
entry 07f0e0
entry 07f530
entry 07f8c0
entry 07fc50
entry 07fd80
entry 07fe60
entry 07feb0
entry 07fec0
entry 07ffa0
entry 080080
entry 080170
entry 0801d0
entry 0801e0
entry 080290
entry 0802a0
entry 0802c0
entry 0802e0
entry 0802f0
entry 080310
entry 080330
entry 081200
entry 0812c0
entry 0813b0
entry 0814c0
entry 0816d0
entry 0816e0
entry 084650
entry 0846a0
entry 084950
entry 085360
entry 085410
entry 085450
entry 085580
entry 0856c0
entry 085ba0
entry 085d20
entry 085e90
entry 085f20
entry 086080
entry 086100
entry 086140
entry 0862e0
entry 086490
entry 086530
entry 0866b0
entry 0868d0
entry 086970
entry 086a50
entry 086b60
entry 086d20
entry 086de0
entry 086e20
entry 086ef0
entry 087080
entry 087290
entry 087470
entry 088030
entry 088040
entry 0881c0
entry 088210
entry 0888d0
entry 088a90
entry 088d20
entry 088fb0
entry 088fc0
entry 0892c0
entry 089950
entry 089d80
entry 08a220
entry 08a770
entry 08a850
entry 08aa20
entry 08ae30
entry 08b050
entry 08b070
entry 08b440
entry 08b600
entry 08b650
entry 08b680
entry 08b6c0
entry 08b7f0
entry 08c0e0
entry 08c220
entry 08c2c0
entry 08c2f0
entry 08c480
entry 08c740
entry 08c7a0
entry 08c940
entry 08cb50
entry 08ce20
entry 08ce40
entry 08d1c0
entry 08d4b0
entry 08d8a0
entry 08db90
entry 08dc00
entry 08dc40
entry 08df00
entry 08e020
entry 08e1f0
entry 08e520
entry 08e580
entry 08e600
entry 08e700
entry 08e770
entry 08e7d0
entry 08e8e0
entry 08ec60
entry 08ef20
entry 08ef80
entry 08efd0
entry 08f1a0
entry 08f230
entry 08f2b0
entry 08f2d0
entry 08f2f0
entry 08f310
entry 08f340
entry 08f360
entry 08f370
entry 08f8c0
entry 08f970
entry 08fa10
entry 08fbb0
entry 090430
entry 0905d0
entry 090980
entry 0911b0
entry 0914c0
entry 091910
entry 092ec0
entry 092f50
entry 095db0
entry 095dc0
entry 095dd0
entry 095de0
entry 095df0
entry 0976f0
entry 097730
entry 0978b0
entry 097d00
entry 097e90
entry 097ec0
entry 097f90
entry 0980e0
entry 0982d0
entry 098600
entry 098750
entry 0990a0
entry 099110
entry 0993f0
entry 099530
entry 099660
entry 0996e0
entry 099700
entry 0997c0
entry 099870
entry 099a00
entry 099bb0
entry 099d40
entry 099eb0
entry 09a280
entry 09a520
entry 09a6e0
entry 09a7c0
entry 09a970
entry 09aa40
entry 09b070
entry 09b170
entry 09b3e0
entry 09b400
entry 09b5b0
entry 09b770
entry 09bd80
entry 09bee0
entry 09c1c0
entry 09c240
entry 09c2a0
entry 09c6f0
entry 09c700
entry 09c7e0
entry 09c9a0
entry 09ce40
entry 09d300
entry 09d5a0
entry 09d770
entry 09dae0
entry 09de50
entry 09f470
entry 09f7c0
entry 09f940
entry 09fbf0
entry 09fc00
entry 09fc10
entry 09fc30
entry 09fd90
entry 0a01d0
entry 0a03e0
entry 0a05b0
entry 0a07f0
entry 0a0b50
entry 0a0bf0
entry 0a0d30
entry 0a0d50
entry 0a0ff0
entry 0a11b0
entry 0a1280
entry 0a1690
entry 0a16d0
entry 0a16e0
entry 0a16f0
entry 0a2550
entry 0a2830
entry 0a28b0
entry 0a28e0
entry 0a2970
entry 0a2a00
entry 0a2a10
entry 0a2a20
entry 0a2a40
entry 0a2a90
entry 0a2eb0
entry 0a3040
entry 0a31f0
entry 0a32d0
entry 0a33a0
entry 0a33c0
entry 0a3450
entry 0a3720
entry 0a3760
entry 0a37d0
entry 0a3860
entry 0a39f0
entry 0a3a40
entry 0a3a90
entry 0a3b10
entry 0a3b70
entry 0a3b80
entry 0a3be0
entry 0a3c40
entry 0a3cf0
entry 0a3d30
entry 0a3e60
entry 0a3f20
entry 0a3f80
entry 0a4030
entry 0a40c0
entry 0a4170
entry 0a4310
entry 0a4370
entry 0a44f0
entry 0a4560
entry 0a5c80
entry 0a5cb0
entry 0a5cd0
entry 0a5cf0
entry 0a5d20
entry 0a5d50
entry 0a5d90
entry 0a5f00
entry 0a6020
entry 0a64f0
entry 0a6510
entry 0a6530
entry 0a65d0
entry 0a6620
entry 0a6640
entry 0a66b0
entry 0a6750
entry 0a6800
entry 0a6840
entry 0a68c0
entry 0a6970
entry 0a6aa0
entry 0a6b90
entry 0a6c60
entry 0a6d10
entry 0a6da0
entry 0a6df0
entry 0a6e30
entry 0a6e80
entry 0a71d0
entry 0ab730
entry 0ab750
entry 0ab770
entry 0ab7e0
entry 0ab840
entry 0abab0
entry 0abc70
entry 0abda0
entry 0abeb0
entry 0abf10
entry 0ac070
entry 0ac080
entry 0ac0a0
entry 0ac110
entry 0ac150
entry 0ac2d0
entry 0ac2e0
entry 0ac2f0
entry 0ac300
entry 0ac370
entry 0ac3b0
entry 0ac4b0
entry 0ac600
entry 0ac630
entry 0ac6d0
entry 0ac8a0
entry 0ac8d0
entry 0ac8f0
entry 0acb40
entry 0ad2c0
entry 0ad510
entry 0ad5b0
entry 0ad9c0
entry 0adae0
entry 0adcc0
entry 0adcf0
entry 0add10
entry 0ade80
entry 0adea0
entry 0adf00
entry 0ae3b0
entry 0ae8b0
entry 0af8e0
entry 0b01b0
entry 0b0420
entry 0b0640
entry 0b0810
entry 0b0970
entry 0b0ad0
entry 0b0f10
entry 0b14b0
entry 0b1520
entry 0b15e0
entry 0b1700
entry 0b1730
entry 0b17b0
entry 0b18b0
entry 0b19f0
entry 0b1b10
entry 0b1b50
entry 0b1bb0
entry 0b1c80
entry 0b1ce0
entry 0b1da0
entry 0b1e30
entry 0b1f30
entry 0b2030
entry 0b2150
entry 0b21e0
entry 0b2310
entry 0b2430
entry 0b24c0
entry 0b25c0
entry 0b26e0
entry 0b2770
entry 0b2870
entry 0b2990
entry 0b2aa0
entry 0b2bd0
entry 0b2d10
entry 0b2e30
entry 0b3010
entry 0b3090
entry 0b5ee0
entry 0b5f20
entry 0b5fd0
entry 0b9a80
entry 0b9b10
entry 00c864
entry 00c950
entry 00d95c
entry 00da48
entry 00de20
entry 00df0c
entry 00e0f0
entry 00e100
entry 00e128
entry 00e138
entry 00e190
entry 00e1a0
entry 0263d0
entry 026404
entry 02643c
entry 031de4
entry 031df8
entry 031e1c
entry 031e30
entry 031e80
entry 0328a8
entry 0328bc
entry 032b5c
entry 032c94
entry 032d60
entry 047750
entry 04777c
entry 047790
entry 0477a0
entry 0477b4
entry 0477c4
entry 0477d4
entry 047804
entry 047834
entry 047858
entry 04787c
entry 0478a0
entry 0478c4
entry 0478e8
entry 05133c
entry 0513a8
entry 0514b8
entry 05153c
entry 051580
entry 051620
entry 052674
entry 05267c
entry 052684
entry 05268c
entry 054968
entry 054974
entry 0549d0
entry 0549dc
entry 054a18
entry 054a38
entry 054a94
entry 054ab4
entry 05837c
entry 0583e0
entry 0583ec
entry 058418
entry 058420
entry 05844c
entry 058478
entry 0584a4
entry 0584d0
entry 058528
entry 058554
entry 058580
entry 05a8cc
entry 05a9f0
entry 05aa94
entry 05aadc
entry 05ab58
entry 05abb4
entry 05acd4
entry 05ad1c
entry 05ade0
entry 05eb40
entry 05eb48
entry 05eb50
entry 05eb58
entry 05eb60
entry 05eb68
entry 05ede0
entry 05ee00
entry 05ee14
entry 05ee38
entry 05ee58
entry 05ee68
entry 063c74
entry 063c9c
entry 063cc4
entry 063cec
entry 063d14
entry 063d3c
entry 063d64
entry 063d8c
entry 063db4
entry 063ddc
entry 06e4f0
entry 06e514
entry 071e04
entry 071e08
entry 071e40
entry 071e88
entry 071ed0
entry 071f18
entry 071f60
entry 071fa8
entry 071ff0
entry 072038
entry 072080
entry 0720c8
entry 07281c
entry 072830
entry 072838
entry 072a8c
entry 07a9a4
entry 07a9b0
entry 07aa20
entry 07aa28
entry 086330
entry 086348
entry 086360
entry 086378
entry 08639c
entry 0863dc
entry 08641c
entry 08645c
entry 0893cc
entry 0893d4
entry 0893dc
entry 0893e4
entry 0893ec
entry 0893f4
entry 0893fc
entry 089404
entry 08940c
entry 089414
entry 089bac
entry 089bb4
entry 089bbc
entry 089bc4
entry 089bcc
entry 089bd4
entry 089bdc
entry 089be4
entry 089bec
entry 089bf4
entry 089fb4
entry 089fbc
entry 089fc4
entry 089fcc
entry 089fd4
entry 089fdc
entry 089fe4
entry 089fec
entry 089ff4
entry 089ffc
entry 08a458
entry 08a460
entry 08a468
entry 08a470
entry 08a478
entry 08a480
entry 08a488
entry 08a490
entry 08a498
entry 08a4a0
entry 08b298
entry 08b2a0
entry 08b2a8
entry 08b2b0
entry 08b2b8
entry 08b2c0
entry 08b2c8
entry 08b2d0
entry 08b2d8
entry 08b2e0
entry 08bb54
entry 08bb5c
entry 08bb64
entry 08bb6c
entry 08bb74
entry 08bb7c
entry 08bb84
entry 08bb8c
entry 08bb94
entry 08bb9c
entry 08be20
entry 08be28
entry 08be30
entry 08be38
entry 08be40
entry 08be48
entry 08be50
entry 08be58
entry 08be60
entry 08be68
entry 090690
entry 0906a0
entry 0906d4
entry 090710
entry 090738
entry 09077c
entry 0907b0
entry 0907ec
entry 090814
entry 0915ec
entry 0915f8
entry 091604
entry 091610
entry 09161c
entry 091628
entry 091634
entry 091640
entry 09164c
entry 091658
entry 091664
entry 091670
entry 09167c
entry 091688
entry 091694
entry 0916a0
entry 0916ac
entry 0916b8
entry 0916c4
entry 0916d0
entry 0916dc
entry 0916e8
entry 0916f4
entry 091700
entry 09170c
entry 091718
entry 091724
entry 091730
entry 09173c
entry 091748
entry 091754
entry 091760
entry 09176c
entry 091778
entry 091784
entry 091790
entry 09179c
entry 0917a8
entry 0917b4
entry 0917c0
entry 091a24
entry 091a30
entry 091a3c
entry 091a48
entry 091a54
entry 091a60
entry 091a6c
entry 091a78
entry 091a84
entry 091a90
entry 091a9c
entry 091aa8
entry 091ab4
entry 091ac0
entry 091acc
entry 091ad8
entry 091ae4
entry 091af0
entry 091afc
entry 091b08
entry 091b14
entry 091b20
entry 091b2c
entry 091b38
entry 091b44
entry 091b50
entry 091b5c
entry 091b68
entry 091b74
entry 091b80
entry 091b8c
entry 091b98
entry 091ba4
entry 091bb0
entry 091bbc
entry 091bc8
entry 091bd4
entry 091be0
entry 097d54
entry 097d5c
entry 097d68
entry 097d74
entry 097d80
entry 097d8c
entry 097d98
entry 0abb94
edge 00143c 06e450
edge 00143c 0a6620
edge 00143c 0ab750
edge 00143c 0ac080
edge 001668 0634e0
edge 001668 063510
edge 001668 063520
edge 001668 063530
edge 001668 063540
edge 001668 0737e0
edge 001668 073810
edge 001668 073820
edge 001668 073860
edge 001668 073870
edge 001668 09fc00
edge 001668 09fc10
edge 001668 0a5c80
edge 001668 0a5cb0
edge 001668 0ab730
edge 001668 0ac070
edge 001668 0ac2e0
edge 001668 0ac2f0
edge 001668 0ac300
edge 001668 0ac370
edge 001668 0ac3b0
edge 001668 0b0f10
edge 001740 001660
edge 001740 0017e0
edge 001740 001b80
edge 001740 01c980
edge 001740 01ca50
edge 001740 01dfd0
edge 001740 01e120
edge 001740 01e2e0
edge 001740 01e320
edge 001740 01e360
edge 001740 01e680
edge 001740 01e720
edge 001740 01e890
edge 001740 01e970
edge 001740 020970
edge 001740 020f30
edge 001740 020ff0
edge 001740 021110
edge 001740 021320
edge 001740 021410
edge 001740 026390
edge 001740 02bb80
edge 001740 02bc30
edge 001740 02bcc0
edge 001740 02bd90
edge 001740 044860
edge 001740 047f30
edge 001740 04f0e0
edge 001740 04f180
edge 001740 04f220
edge 001740 04f350
edge 001740 057750
edge 001740 062690
edge 001740 0637b0
edge 001740 0639e0
edge 001740 063b00
edge 001740 063e40
edge 001740 063eb0
edge 001740 063f40
edge 001740 064020
edge 001740 0647c0
edge 001740 064f70
edge 001740 065710
edge 001740 0657a0
edge 001740 065ae0
edge 001740 065b80
edge 001740 065da0
edge 001740 065e40
edge 001740 066140
edge 001740 0662e0
edge 001740 066490
edge 001740 066560
edge 001740 0666d0
edge 001740 0669c0
edge 001740 067340
edge 001740 06b190
edge 001740 06b8f0
edge 001740 06b920
edge 001740 06ca80
edge 001740 0739a0
edge 001740 073b40
edge 001740 0744d0
edge 001740 074550
edge 001740 07acc0
edge 001740 07bae0
edge 001740 07ca00
edge 001740 07cab0
edge 001740 07cb90
edge 001740 084650
edge 001740 085360
edge 001740 08b650
edge 001740 08c0e0
edge 001740 08c2c0
edge 001740 08c2f0
edge 001740 08e020
edge 001740 08e520
edge 001740 08e580
edge 001740 08e600
edge 001740 08e700
edge 001740 08e770
edge 001740 09a6e0
edge 001740 0a05b0
edge 001740 0a0ff0
edge 001740 0a4170
edge 001740 0a4370
edge 001740 0a6020
edge 001740 0a6640
edge 001740 0a66b0
edge 001740 0a6750
edge 001740 0a6800
edge 001740 0abab0
edge 001740 0abda0
edge 001740 0ac2d0
edge 001740 0ac4b0
edge 001740 0ac630
edge 001740 0ac6d0
edge 001740 0ac8f0
edge 001740 0acb40
edge 001740 0adae0
edge 001740 0adcf0
edge 001740 0add10
edge 001740 0ade80
edge 001740 0adea0
edge 001740 0adf00
edge 001740 0b15e0
edge 001740 0b1bb0
edge 001740 0b1ce0
edge 001740 0b3090
edge 001b50 001800
edge 0044fc 07bc60
edge 004bf8 07bc60
edge 004d08 07bdd0
edge 008f0c 07bc60
edge 009244 07bc60
edge 0093a4 07bc60
edge 0093c4 07bdd0
edge 009934 07bc60
edge 00c704 00c864
edge 00c704 00c868
edge 00c8a8 00c950
edge 00c8a8 00c960
edge 00d7fc 00d95c
edge 00d7fc 00d960
edge 00d9a0 00da48
edge 00d9a0 00da58
edge 00dcc0 00de20
edge 00dcc0 00de24
edge 00de64 00df0c
edge 00de64 00df1c
edge 00e048 00e0f0
edge 00e048 00e100
edge 00e048 00e128
edge 00e048 00e138
edge 00e048 00e190
edge 00e048 00e1a0
edge 00e048 00e1d0
edge 00ee84 07bc60
edge 00ef24 07bc60
edge 00ff98 07bdd0
edge 0100ac 07bdd0
edge 011b6c 07bc60
edge 0199b8 01d320
edge 0199e8 01d2a0
edge 0199e8 01d3c0
edge 0199e8 01d650
edge 019a00 01d2a0
edge 019a00 01d4b0
edge 019a00 01d5b0
edge 019a40 01cf90
edge 019a70 019350
edge 019a70 01cec0
edge 019a70 01d190
edge 019a88 019600
edge 019a88 01cec0
edge 019a88 01d080
edge 01ab54 003970
edge 01ab54 0039c0
edge 01ab54 003aa0
edge 01ab54 003c80
edge 01ab54 004120
edge 01ab54 004200
edge 01ab54 004410
edge 01ab54 0044a0
edge 01ab54 004bd0
edge 01ab54 004ce0
edge 01ab54 0053f0
edge 01ab54 005510
edge 01ab54 007840
edge 01ab54 007b90
edge 01ab54 007e90
edge 01ab54 007fc0
edge 01ab54 008130
edge 01ab54 0081d0
edge 01ab54 008670
edge 01ab54 008800
edge 01ab54 008bb0
edge 01ab54 008be0
edge 01ab54 008df0
edge 01ab54 008e50
edge 01ab54 008eb0
edge 01ab54 008f50
edge 01ab54 0090f0
edge 01ab54 009140
edge 01ab54 009210
edge 01ab54 009370
edge 01ab54 009900
edge 01ab54 0099b0
edge 01ab54 009a20
edge 01ab54 009a90
edge 01ab54 009b80
edge 01ab54 009d30
edge 01ab54 009ed0
edge 01ab54 009f40
edge 01ab54 00a040
edge 01ab54 00aa20
edge 01ab54 00ab90
edge 01ab54 00b7f0
edge 01ab54 00c6b0
edge 01ab54 00d790
edge 01ab54 00e2f0
edge 01ab54 00e9a0
edge 01ab54 00ee50
edge 01ab54 00eef0
edge 01ab54 00f8f0
edge 01ab54 00fb70
edge 01ab54 00ff70
edge 01ab54 010080
edge 01ab54 010100
edge 01ab54 0101d0
edge 01ab54 0102d0
edge 01ab54 0103a0
edge 01ab54 0104c0
edge 01ab54 0105b0
edge 01ab54 010620
edge 01ab54 010700
edge 01ab54 0107f0
edge 01ab54 0109b0
edge 01ab54 010a50
edge 01ab54 010b20
edge 01ab54 011b30
edge 01ab54 0121f0
edge 01ab54 0124a0
edge 01ad84 0197e0
edge 01b010 07feb0
edge 01b010 07fec0
edge 01b010 07ffa0
edge 01b010 080080
edge 01b010 080170
edge 01b010 0801d0
edge 01b010 0801e0
edge 01b010 080290
edge 01b010 0802a0
edge 01b010 0802c0
edge 01b010 0802e0
edge 01b010 0802f0
edge 01b010 080310
edge 01b010 080330
edge 01b010 081200
edge 01b010 0812c0
edge 01b010 0816d0
edge 01b350 0813b0
edge 01b350 0814c0
edge 01b368 0197e0
edge 01b4a8 0816e0
edge 01c0f0 003970
edge 01c0f0 008be0
edge 01c1a8 0197e0
edge 01c98c 01a6b0
edge 01c98c 01b540
edge 01c98c 01b550
edge 01c98c 01b6d0
edge 01ca68 01a6b0
edge 01ca68 01afd0
edge 01ca68 01baa0
edge 01ca68 01bb80
edge 01ca68 01bde0
edge 01ca68 01bf60
edge 01ca68 01c390
edge 01ca84 01a6b0
edge 01ca84 01afd0
edge 01ca84 01baa0
edge 01ca84 01bb10
edge 01ca84 01bde0
edge 01ca84 01bf60
edge 01ca84 01c390
edge 0263b0 0263d0
edge 0263b0 026404
edge 0263b0 02643c
edge 0263b0 02647c
edge 02b9ac 020230
edge 02b9ac 021540
edge 02b9d8 01f0d0
edge 02b9d8 01f220
edge 02b9d8 01f370
edge 02b9d8 01f3e0
edge 02b9d8 01f4c0
edge 02b9d8 01f7d0
edge 02b9d8 01f870
edge 02b9d8 01f8e0
edge 02b9d8 01f9f0
edge 02b9d8 01fa90
edge 02b9d8 020b00
edge 02b9d8 020da0
edge 02b9d8 020e20
edge 02b9d8 020ea0
edge 02b9d8 020f80
edge 02b9d8 021090
edge 02b9d8 021210
edge 02b9d8 021280
edge 02b9d8 0213a0
edge 02b9d8 021560
edge 02b9d8 021620
edge 02b9d8 026480
edge 031d44 031de4
edge 031d44 031df8
edge 031d44 031e1c
edge 031d44 031e30
edge 031d44 031e80
edge 031d44 031ec0
edge 032808 0328a8
edge 032808 0328bc
edge 032808 032b5c
edge 032808 032c94
edge 032808 032d60
edge 032808 033c64
edge 042dc0 043560
edge 042dc0 043710
edge 04770c 047750
edge 04770c 04777c
edge 04770c 047790
edge 04770c 0477a0
edge 04770c 0477b4
edge 04770c 0477c4
edge 04770c 0477d4
edge 04770c 047804
edge 04770c 047834
edge 04770c 047858
edge 04770c 04787c
edge 04770c 0478a0
edge 04770c 0478c4
edge 04770c 0478e8
edge 04770c 047914
edge 051320 05133c
edge 051320 0513a8
edge 051320 0514b8
edge 051320 05153c
edge 051320 051580
edge 051320 051620
edge 052644 052674
edge 052644 05267c
edge 052644 052684
edge 052644 05268c
edge 054934 054968
edge 054934 054974
edge 054934 0549d0
edge 054934 0549dc
edge 054934 054a18
edge 054934 054a38
edge 054934 054a94
edge 054934 054ab4
edge 054934 054b14
edge 057324 062bd0
edge 057324 062cc0
edge 057324 062e10
edge 057324 062f90
edge 057374 0512d0
edge 057374 051980
edge 057374 056240
edge 057374 056680
edge 057374 057b90
edge 057374 058720
edge 057374 0590e0
edge 057374 0592e0
edge 057374 059a00
edge 057374 059d20
edge 057374 05a0d0
edge 057374 05a600
edge 057374 05a730
edge 057374 05a840
edge 057374 05c1f0
edge 05833c 05837c
edge 05833c 0583e0
edge 05833c 0583ec
edge 05833c 058410
edge 05833c 058418
edge 05833c 058420
edge 05833c 05844c
edge 05833c 058478
edge 05833c 0584a4
edge 05833c 0584d0
edge 05833c 0584fc
edge 05833c 058528
edge 05833c 058554
edge 05833c 058580
edge 05a8a4 05a8cc
edge 05a8a4 05a9f0
edge 05a8a4 05aa94
edge 05a8a4 05aadc
edge 05a8a4 05ab58
edge 05a8a4 05abb4
edge 05a8a4 05acd4
edge 05a8a4 05ad1c
edge 05a8a4 05ade0
edge 05eb1c 05eb40
edge 05eb1c 05eb48
edge 05eb1c 05eb50
edge 05eb1c 05eb58
edge 05eb1c 05eb60
edge 05eb1c 05eb68
edge 05edc0 05ede0
edge 05edc0 05ee00
edge 05edc0 05ee14
edge 05edc0 05ee38
edge 05edc0 05ee58
edge 05edc0 05ee68
edge 05edc0 05ee80
edge 063c1c 063c74
edge 063c1c 063c9c
edge 063c1c 063cc4
edge 063c1c 063cec
edge 063c1c 063d14
edge 063c1c 063d3c
edge 063c1c 063d64
edge 063c1c 063d8c
edge 063c1c 063db4
edge 063c1c 063ddc
edge 065ee8 065fc0
edge 065ef0 066000
edge 065ef8 065f80
edge 06e468 06e4f0
edge 06e468 06e514
edge 06e468 06e518
edge 06e564 047040
edge 06e564 063230
edge 06e564 063320
edge 06e564 06ea20
edge 06e564 06ebb0
edge 06e564 073c40
edge 06e564 073d90
edge 06e564 0a0d30
edge 06e564 0a0d50
edge 06e564 0ad5b0
edge 06e564 0ad9c0
edge 06e564 0b14b0
edge 06e564 0b1520
edge 071dd0 071e04
edge 071dd0 071e08
edge 071dd0 071e40
edge 071dd0 071e88
edge 071dd0 071ed0
edge 071dd0 071f18
edge 071dd0 071f60
edge 071dd0 071fa8
edge 071dd0 071ff0
edge 071dd0 072038
edge 071dd0 072080
edge 071dd0 0720c8
edge 072804 07281c
edge 072804 072830
edge 072804 072838
edge 072804 072a8c
edge 072804 072a98
edge 07a96c 07a9a4
edge 07a96c 07a9b0
edge 07a96c 07a9bc
edge 07a9e0 07aa20
edge 07a9e0 07aa28
edge 07a9e0 07aa30
edge 07acb8 04d190
edge 07acb8 04d370
edge 07acb8 04d450
edge 07acb8 04d610
edge 084674 01afd0
edge 084674 01baa0
edge 084698 01afd0
edge 084698 01baa0
edge 08536c 01afd0
edge 08536c 01baa0
edge 086300 086330
edge 086300 086348
edge 086300 086360
edge 086300 086378
edge 086300 08639c
edge 086300 0863dc
edge 086300 08641c
edge 086300 08645c
edge 0881dc 086080
edge 0881dc 086100
edge 0881dc 086140
edge 0881dc 0862e0
edge 0881dc 086490
edge 0892dc 0893cc
edge 0892dc 0893d4
edge 0892dc 0893dc
edge 0892dc 0893e4
edge 0892dc 0893ec
edge 0892dc 0893f4
edge 0892dc 0893fc
edge 0892dc 089404
edge 0892dc 08940c
edge 0892dc 089414
edge 0892dc 08941c
edge 089ab4 089bac
edge 089ab4 089bb4
edge 089ab4 089bbc
edge 089ab4 089bc4
edge 089ab4 089bcc
edge 089ab4 089bd4
edge 089ab4 089bdc
edge 089ab4 089be4
edge 089ab4 089bec
edge 089ab4 089bf4
edge 089ab4 089bfc
edge 089ebc 089fb4
edge 089ebc 089fbc
edge 089ebc 089fc4
edge 089ebc 089fcc
edge 089ebc 089fd4
edge 089ebc 089fdc
edge 089ebc 089fe4
edge 089ebc 089fec
edge 089ebc 089ff4
edge 089ebc 089ffc
edge 089ebc 08a004
edge 08a360 08a458
edge 08a360 08a460
edge 08a360 08a468
edge 08a360 08a470
edge 08a360 08a478
edge 08a360 08a480
edge 08a360 08a488
edge 08a360 08a490
edge 08a360 08a498
edge 08a360 08a4a0
edge 08a360 08a4a8
edge 08b1a0 08b298
edge 08b1a0 08b2a0
edge 08b1a0 08b2a8
edge 08b1a0 08b2b0
edge 08b1a0 08b2b8
edge 08b1a0 08b2c0
edge 08b1a0 08b2c8
edge 08b1a0 08b2d0
edge 08b1a0 08b2d8
edge 08b1a0 08b2e0
edge 08b1a0 08b2e8
edge 08ba5c 08bb54
edge 08ba5c 08bb5c
edge 08ba5c 08bb64
edge 08ba5c 08bb6c
edge 08ba5c 08bb74
edge 08ba5c 08bb7c
edge 08ba5c 08bb84
edge 08ba5c 08bb8c
edge 08ba5c 08bb94
edge 08ba5c 08bb9c
edge 08ba5c 08bba4
edge 08bd30 08be20
edge 08bd30 08be28
edge 08bd30 08be30
edge 08bd30 08be38
edge 08bd30 08be40
edge 08bd30 08be48
edge 08bd30 08be50
edge 08bd30 08be58
edge 08bd30 08be60
edge 08bd30 08be68
edge 08bd30 08be70
edge 08c128 086b60
edge 08c128 087080
edge 08c128 087290
edge 08c128 087470
edge 08c128 088030
edge 08c128 088040
edge 08c128 0881c0
edge 08c128 088210
edge 08c128 0888d0
edge 08c128 088a90
edge 08c128 088fb0
edge 08c128 088fc0
edge 08c14c 086b60
edge 08c14c 087080
edge 08c14c 087290
edge 08c14c 087470
edge 08c14c 088030
edge 08c14c 088040
edge 08c14c 0881c0
edge 08c14c 088210
edge 08c14c 0888d0
edge 08c14c 088a90
edge 08c14c 088fb0
edge 08c14c 088fc0
edge 08f128 06bc30
edge 08f128 06bc90
edge 08f128 06bca0
edge 08f128 06bcb0
edge 08f128 072ca0
edge 08f128 072f30
edge 08f128 072fd0
edge 09065c 090690
edge 09065c 0906a0
edge 09065c 0906d4
edge 09065c 090710
edge 09065c 090738
edge 09065c 09077c
edge 09065c 0907b0
edge 09065c 0907ec
edge 09065c 090814
edge 09065c 090854
edge 091518 0915ec
edge 091518 0915f8
edge 091518 091604
edge 091518 091610
edge 091518 09161c
edge 091518 091628
edge 091518 091634
edge 091518 091640
edge 091518 09164c
edge 091518 091658
edge 091518 091664
edge 091518 091670
edge 091518 09167c
edge 091518 091688
edge 091518 091694
edge 091518 0916a0
edge 091518 0916ac
edge 091518 0916b8
edge 091518 0916c4
edge 091518 0916d0
edge 091518 0916dc
edge 091518 0916e8
edge 091518 0916f4
edge 091518 091700
edge 091518 09170c
edge 091518 091718
edge 091518 091724
edge 091518 091730
edge 091518 09173c
edge 091518 091748
edge 091518 091754
edge 091518 091760
edge 091518 09176c
edge 091518 091778
edge 091518 091784
edge 091518 091790
edge 091518 09179c
edge 091518 0917a8
edge 091518 0917b4
edge 091518 0917c0
edge 091518 0917cc
edge 091950 091a24
edge 091950 091a30
edge 091950 091a3c
edge 091950 091a48
edge 091950 091a54
edge 091950 091a60
edge 091950 091a6c
edge 091950 091a78
edge 091950 091a84
edge 091950 091a90
edge 091950 091a9c
edge 091950 091aa8
edge 091950 091ab4
edge 091950 091ac0
edge 091950 091acc
edge 091950 091ad8
edge 091950 091ae4
edge 091950 091af0
edge 091950 091afc
edge 091950 091b08
edge 091950 091b14
edge 091950 091b20
edge 091950 091b2c
edge 091950 091b38
edge 091950 091b44
edge 091950 091b50
edge 091950 091b5c
edge 091950 091b68
edge 091950 091b74
edge 091950 091b80
edge 091950 091b8c
edge 091950 091b98
edge 091950 091ba4
edge 091950 091bb0
edge 091950 091bbc
edge 091950 091bc8
edge 091950 091bd4
edge 091950 091be0
edge 091950 091bec
edge 097d34 097d54
edge 097d34 097d5c
edge 097d34 097d68
edge 097d34 097d74
edge 097d34 097d80
edge 097d34 097d8c
edge 097d34 097d98
edge 09a084 0982d0
edge 09a084 0990a0
edge 09a084 099110
edge 09a5b8 0982d0
edge 09a7b0 099eb0
edge 09a7b0 09a280
edge 09a7b0 09a520
edge 0a05c8 02e860
edge 0a05c8 02ea30
edge 0a6630 0a6530
edge 0a6630 0a65d0
edge 0ab760 0ab770
edge 0ab760 0ab7e0
edge 0abad8 0abb94
edge 0abad8 0abc24
edge 0abad8 0abc64
edge 0ac090 0ac0a0
edge 0ac090 0ac110
edge 0b9b8c 0b9b3c
)MAP";
// 2B Export (dynamcopb)
const char MAP_2B_EXPORT[] = R"MAP(# Mapa de código i960 para el recompilador (ports.m2, src/rec/i960_analyse.h):
# inicios de función, destinos de saltos/llamadas indirectas y llamadas que vuelven tras datos.
# Solo direcciones, nada de la ROM.
entry 000330
entry 0003a0
entry 0003e0
entry 000420
entry 000460
entry 0004a0
entry 0004e0
entry 000510
entry 000540
entry 0005c0
entry 0005f0
entry 0006b0
entry 000720
entry 000950
entry 000b10
entry 000b20
entry 000c60
entry 001300
entry 001490
entry 0014f0
entry 001650
entry 001670
entry 0017d0
entry 001800
entry 001930
entry 0019c0
entry 001ae0
entry 001b30
entry 001b70
entry 001f90
entry 0020b0
entry 0026d0
entry 0027a0
entry 002c00
entry 002ca0
entry 002e60
entry 002e80
entry 002ea0
entry 002f40
entry 002f60
entry 002fd0
entry 003000
entry 003080
entry 0030d0
entry 010dd0
entry 010e70
entry 010eb0
entry 011170
entry 011430
entry 011bd0
entry 011c20
entry 011c40
entry 011ca0
entry 011d30
entry 012210
entry 012470
entry 0124c0
entry 0126d0
entry 012860
entry 012ae0
entry 012c70
entry 012c90
entry 012cd0
entry 012d30
entry 012da0
entry 012ef0
entry 012f70
entry 012ff0
entry 0131a0
entry 0131f0
entry 013240
entry 0135d0
entry 013b00
entry 013b10
entry 013bd0
entry 013cc0
entry 013dd0
entry 013e40
entry 013e80
entry 013fb0
entry 014150
entry 014310
entry 014370
entry 014380
entry 014390
entry 0143a0
entry 015160
entry 015300
entry 015ff0
entry 0160e0
entry 0163d0
entry 0166c0
entry 016770
entry 016820
entry 016920
entry 016a00
entry 016a40
entry 016ab0
entry 016b30
entry 016cd0
entry 016df0
entry 016f50
entry 016ff0
entry 017100
entry 017290
entry 017390
entry 017440
entry 017590
entry 017d90
entry 017f80
entry 018880
entry 018950
entry 018990
entry 018ef0
entry 019080
entry 0190f0
entry 0191f0
entry 019660
entry 019780
entry 019c10
entry 019e20
entry 019f10
entry 01a080
entry 01a0d0
entry 01a270
entry 01a3c0
entry 01a4a0
entry 01a510
entry 01a650
entry 01a820
entry 01abb0
entry 01aca0
entry 01acd0
entry 01ad80
entry 01b110
entry 01b1e0
entry 01b2f0
entry 01b7d0
entry 01bc20
entry 01bcb0
entry 01be50
entry 01bea0
entry 01bf40
entry 01bfe0
entry 01c430
entry 01c4d0
entry 01c670
entry 01c990
entry 01c9f0
entry 01ca40
entry 01cc10
entry 01cca0
entry 01cd20
entry 01cd40
entry 01cd60
entry 01cd80
entry 01cdb0
entry 01cdd0
entry 01cde0
entry 01d330
entry 01d3e0
entry 01d480
entry 01d620
entry 01d9a0
entry 01da00
entry 01dbe0
entry 01dcb0
entry 01f740
entry 01f820
entry 01f8f0
entry 01f910
entry 01f9a0
entry 01fc70
entry 01fcb0
entry 01fd20
entry 01fdb0
entry 01ff40
entry 01ff90
entry 01ffe0
entry 020060
entry 0200c0
entry 0200d0
entry 020130
entry 020190
entry 020240
entry 020280
entry 0203b0
entry 020470
entry 0204d0
entry 020580
entry 020610
entry 0206c0
entry 020860
entry 0208c0
entry 020a40
entry 020ab0
entry 020be0
entry 020cd0
entry 020da0
entry 020e50
entry 020ee0
entry 020f30
entry 020f70
entry 020fc0
entry 022120
entry 0221b0
entry 0251b0
entry 0251c0
entry 0251d0
entry 0251e0
entry 0251f0
entry 026af0
entry 026b30
entry 026cb0
entry 026cd0
entry 026cf0
entry 026d60
entry 026dc0
entry 026de0
entry 0271f0
entry 027320
entry 027330
entry 0276a0
entry 0277b0
entry 027b30
entry 028120
entry 028130
entry 028140
entry 0281b0
entry 0281f0
entry 0282f0
entry 028440
entry 028470
entry 028510
entry 0286e0
entry 028710
entry 028730
entry 028980
entry 029100
entry 029350
entry 0293f0
entry 029800
entry 029920
entry 029b00
entry 029b30
entry 029b50
entry 029cc0
entry 029ce0
entry 029d40
entry 02aa30
entry 02ab70
entry 02ab80
entry 02aba0
entry 02ad00
entry 02b130
entry 02b320
entry 02b4d0
entry 02b710
entry 02b8b0
entry 02b990
entry 02ba70
entry 02bb10
entry 02bc50
entry 02bc70
entry 02bda0
entry 02bde0
entry 02bf10
entry 02c0d0
entry 02c100
entry 02c110
entry 02c150
entry 02c160
entry 02c1c0
entry 02c1e0
entry 02c290
entry 02c430
entry 02c4f0
entry 02c530
entry 02c680
entry 02cdc0
entry 02ce40
entry 02dad0
entry 02f360
entry 02f570
entry 02f8e0
entry 02fc50
entry 030010
entry 0303d0
entry 030560
entry 030770
entry 030cf0
entry 030d70
entry 030ee0
entry 030fb0
entry 031130
entry 031160
entry 0311e0
entry 031370
entry 032c40
entry 032da0
entry 032f80
entry 033f20
entry 034400
entry 034620
entry 034b70
entry 034e60
entry 035da0
entry 036070
entry 036200
entry 036340
entry 036480
entry 0365a0
entry 036750
entry 036b90
entry 036c80
entry 036d90
entry 036ef0
entry 037190
entry 037270
entry 037440
entry 037590
entry 037670
entry 037da0
entry 037f90
entry 038500
entry 038510
entry 038690
entry 038710
entry 038810
entry 038a60
entry 038b40
entry 038bb0
entry 038da0
entry 038e60
entry 038f20
entry 039350
entry 039380
entry 0395b0
entry 039640
entry 0396a0
entry 039770
entry 039780
entry 0397d0
entry 039940
entry 039a10
entry 039a70
entry 039b40
entry 039d10
entry 039e80
entry 039f80
entry 03a0b0
entry 03a160
entry 03a230
entry 03a300
entry 03a470
entry 03a570
entry 03a7d0
entry 03a7f0
entry 03a990
entry 03ab40
entry 03b150
entry 03b2b0
entry 03b580
entry 03b600
entry 03b660
entry 03bab0
entry 03bac0
entry 03bba0
entry 03bd80
entry 03c220
entry 03c6e0
entry 03c980
entry 03cb50
entry 03cec0
entry 03d230
entry 03d460
entry 03d8f0
entry 03da70
entry 03dbd0
entry 03de40
entry 03df90
entry 03e470
entry 03e960
entry 03e980
entry 03ed00
entry 03ef00
entry 03efd0
entry 03f050
entry 03f080
entry 03f0b0
entry 03f280
entry 03f400
entry 03f570
entry 03fc30
entry 03fd20
entry 03fef0
entry 040250
entry 040330
entry 040810
entry 040850
entry 040860
entry 040870
entry 0416d0
entry 0419b0
entry 041a30
entry 041a60
entry 041af0
entry 041b80
entry 041b90
entry 041ba0
entry 041bc0
entry 041c10
entry 042430
entry 0425d0
entry 0428e0
entry 042a00
entry 042a80
entry 042ae0
entry 042b30
entry 042c10
entry 042df0
entry 042fe0
entry 043290
entry 043370
entry 043580
entry 043610
entry 043ba0
entry 043d40
entry 043e50
entry 044560
entry 044680
entry 0447a0
entry 044970
entry 0469b0
entry 046d00
entry 0470a0
entry 0470d0
entry 0472a0
entry 047410
entry 0478b0
entry 047a40
entry 047bf0
entry 047df0
entry 047e20
entry 048030
entry 048200
entry 048260
entry 048300
entry 0484a0
entry 0484f0
entry 0485c0
entry 048720
entry 048cb0
entry 048d60
entry 048dd0
entry 048f10
entry 049000
entry 0490b0
entry 0491b0
entry 049270
entry 049350
entry 0493c0
entry 049570
entry 04a0a0
entry 04a210
entry 04a960
entry 04aaa0
entry 04afa0
entry 04bad0
entry 04c010
entry 04c2d0
entry 04cc70
entry 04d060
entry 04d430
entry 04d4f0
entry 04d9b0
entry 04e050
entry 04e700
entry 04e8d0
entry 04e920
entry 04ebb0
entry 04ec50
entry 04f100
entry 04f650
entry 04f8d0
entry 04fcd0
entry 04fde0
entry 051f50
entry 052200
entry 0536b0
entry 053730
entry 053820
entry 057590
entry 0579f0
entry 057b40
entry 057b70
entry 057c40
entry 057d90
entry 057f80
entry 0582a0
entry 0583e0
entry 058d30
entry 058da0
entry 059070
entry 0591a0
entry 0592d0
entry 059350
entry 059370
entry 059430
entry 0594e0
entry 059670
entry 059820
entry 0599b0
entry 059b20
entry 059ef0
entry 05a350
entry 05a430
entry 05a560
entry 05a6d0
entry 05b790
entry 05bb10
entry 05cf80
entry 05d240
entry 05d4e0
entry 05d5d0
entry 05dc80
entry 05dfa0
entry 05e460
entry 05e680
entry 05e9d0
entry 05ede0
entry 05ee10
entry 05ee30
entry 05f010
entry 05f090
entry 05f140
entry 05f460
entry 05f7f0
entry 05f820
entry 05f850
entry 05f890
entry 05f8d0
entry 05f900
entry 05fb70
entry 05fd90
entry 05fe90
entry 05ff80
entry 05ffe0
entry 060010
entry 060130
entry 060720
entry 060910
entry 060a20
entry 060a90
entry 060c10
entry 060c40
entry 060cb0
entry 060d40
entry 060db0
entry 060e50
entry 0614d0
entry 0614f0
entry 061510
entry 061560
entry 0619b0
entry 061d40
entry 0620d0
entry 062200
entry 0622e0
entry 063a00
entry 063da0
entry 063ff0
entry 064290
entry 0644c0
entry 064900
entry 064e90
entry 065380
entry 0653f0
entry 0654b0
entry 0654f0
entry 065510
entry 0655c0
entry 065840
entry 065870
entry 065a10
entry 065b00
entry 065c00
entry 065ca0
entry 065d60
entry 065e80
entry 066120
entry 066140
entry 066190
entry 066260
entry 0662b0
entry 066330
entry 066460
entry 066480
entry 0665c0
entry 066710
entry 066740
entry 0667d0
entry 066840
entry 066a40
entry 066a80
entry 066be0
entry 066d50
entry 067290
entry 067410
entry 067570
entry 067600
entry 067740
entry 0677c0
entry 0677f0
entry 067800
entry 067980
entry 067b30
entry 067bd0
entry 067d60
entry 067f80
entry 068020
entry 068100
entry 068210
entry 0682f0
entry 068420
entry 0684e0
entry 068520
entry 0685f0
entry 068780
entry 068990
entry 068b70
entry 069750
entry 069760
entry 0698e0
entry 069930
entry 06a120
entry 06a320
entry 06a630
entry 06a8c0
entry 06a8d0
entry 06a8e0
entry 06abd0
entry 06b250
entry 06b680
entry 06bb20
entry 06c070
entry 06c150
entry 06c320
entry 06c410
entry 06c710
entry 06c730
entry 06c960
entry 06c980
entry 06cd30
entry 06cd50
entry 06cf10
entry 06cf60
entry 06cf90
entry 06cfd0
entry 06d100
entry 06d9f0
entry 06db30
entry 06dbd0
entry 06dc00
entry 06dcc0
entry 0721d0
entry 072270
entry 072300
entry 072410
entry 072740
entry 072780
entry 072b10
entry 0743f0
entry 074470
entry 0747a0
entry 074980
entry 074a20
entry 074be0
entry 074db0
entry 074f70
entry 075200
entry 0753c0
entry 075450
entry 0754c0
entry 0755a0
entry 0757e0
entry 075930
entry 075ae0
entry 075d90
entry 075f80
entry 076210
entry 0764e0
entry 076890
entry 076c60
entry 076cf0
entry 076d50
entry 076d80
entry 076e80
entry 076f20
entry 076f70
entry 077050
entry 077cc0
entry 077dd0
entry 077e80
entry 0780a0
entry 078150
entry 078220
entry 078470
entry 078560
entry 0785c0
entry 0786a0
entry 078860
entry 0789a0
entry 078b00
entry 078e00
entry 078fd0
entry 079130
entry 079300
entry 079c80
entry 079d50
entry 07a0b0
entry 07a3d0
entry 07a740
entry 07ad70
entry 07b160
entry 07b5c0
entry 07b8e0
entry 07b8f0
entry 07ba30
entry 07bb70
entry 07bcc0
entry 07bd50
entry 07bd60
entry 07be10
entry 07be20
entry 07be40
entry 07be60
entry 07be70
entry 07be90
entry 07beb0
entry 07bec0
entry 07bed0
entry 07bef0
entry 07bf00
entry 07bf10
entry 07bf50
entry 07bfa0
entry 07ea90
entry 07eaa0
entry 0803b0
entry 080400
entry 0804d0
entry 080540
entry 080610
entry 0806b0
entry 080c40
entry 0810c0
entry 081320
entry 081430
entry 081450
entry 081740
entry 081a50
entry 081a90
entry 081ad0
entry 081df0
entry 081e90
entry 0820c0
entry 0828b0
entry 082b50
entry 082bc0
entry 082ca0
entry 083050
entry 0830c0
entry 083270
entry 083600
entry 083670
entry 083a10
entry 086f30
entry 089710
entry 089a10
entry 089ab0
entry 089ba0
entry 089c90
entry 08d930
entry 08d9d0
entry 08f210
entry 08f3b0
entry 08f8b0
entry 08fca0
entry 090610
entry 091a70
entry 091dc0
entry 091f40
entry 0921f0
entry 092200
entry 0925f0
entry 0927d0
entry 0928b0
entry 092d10
entry 092db0
entry 092f70
entry 0933b0
entry 093770
entry 0938e0
entry 0943f0
entry 094430
entry 094580
entry 094620
entry 0946c0
entry 094750
entry 0947f0
entry 094970
entry 0949c0
entry 0949f0
entry 094bd0
entry 094e70
entry 094ee0
entry 094fc0
entry 095250
entry 0957b0
entry 096120
entry 096180
entry 096230
entry 096320
entry 096350
entry 096980
entry 096a20
entry 097030
entry 097160
entry 097360
entry 097370
entry 097380
entry 0973a0
entry 097480
entry 097550
entry 097620
entry 097700
entry 097710
entry 097730
entry 0978a0
entry 0978c0
entry 097dc0
entry 097ec0
entry 098790
entry 098d20
entry 099450
entry 099a80
entry 099c20
entry 099d10
entry 099da0
entry 099db0
entry 099e00
entry 099e20
entry 099e40
entry 099e70
entry 099e90
entry 099f60
entry 09a000
entry 09a240
entry 09a9e0
entry 09ab90
entry 09aed0
entry 09b360
entry 09b6c0
entry 09b9f0
entry 09be50
entry 09c2f0
entry 09c3a0
entry 09c920
entry 09cb70
entry 09cd10
entry 09d2e0
entry 09d420
entry 09d680
entry 09d740
entry 09dea0
entry 09df70
entry 09e1a0
entry 09e300
entry 09f930
entry 09ffe0
entry 0a0230
entry 0a03f0
entry 0a0640
entry 0a0b00
entry 0a0d20
entry 0a0d90
entry 0a1170
entry 0a1370
entry 0a1440
entry 0a1590
entry 0a1780
entry 0a18d0
entry 0a1930
entry 0a1cb0
entry 0a2350
entry 0a23b0
entry 0a2410
entry 0a2790
entry 0a2920
entry 0a2be0
entry 0a2c40
entry 0a2de0
entry 0a2ff0
entry 0a32c0
entry 0a32e0
entry 0a3660
entry 0a3950
entry 0a3d40
entry 0a4030
entry 0a40a0
entry 0a40e0
entry 0a43a0
entry 0a44c0
entry 0a4690
entry 0a49c0
entry 0a4a20
entry 0a4aa0
entry 0a4af0
entry 0a4c10
entry 0a4c70
entry 0a5180
entry 0a58d0
entry 0a60e0
entry 0a61c0
entry 0a62f0
entry 0a68b0
entry 0a6ae0
entry 0a6cf0
entry 0a6e00
entry 0a70c0
entry 0a71b0
entry 0a74b0
entry 0a77a0
entry 0a7810
entry 0a78b0
entry 0a7920
entry 0a7f30
entry 0a84e0
entry 0a86c0
entry 0a8820
entry 0a8c40
entry 0a92a0
entry 0a9300
entry 0a95a0
entry 0a9680
entry 0a9770
entry 0a98c0
entry 0a9960
entry 0a9a90
entry 0a9c90
entry 0aa0d0
entry 0aa3e0
entry 0aa830
entry 0aacb0
entry 0aaf30
entry 0aafe0
entry 0ab190
entry 0ab340
entry 0ab470
entry 0ab5e0
entry 0ab640
entry 0ab6c0
entry 0ab7e0
entry 0ab890
entry 0ab8c0
entry 0abaa0
entry 0abb80
entry 0abde0
entry 0abe90
entry 0abf40
entry 0ac030
entry 0ac120
entry 0ac220
entry 0ac280
entry 0ac320
entry 0ac530
entry 0ac830
entry 0ac950
entry 0acb40
entry 0acce0
entry 0acf60
entry 0ad970
entry 0adbb0
entry 0ade20
entry 0ae200
entry 0aea00
entry 0aeba0
entry 0aef50
entry 0af7a0
entry 0afca0
entry 0b0d10
entry 0b0f00
entry 0b0ff0
entry 0b11b0
entry 0b11e0
entry 0b11f0
entry 0b1200
entry 0b1210
entry 0b1220
entry 0b1240
entry 0b1480
entry 0b1680
entry 0b16b0
entry 0b1790
entry 0b17d0
entry 0b1ae0
entry 0b1b10
entry 0b1b60
entry 0b1b80
entry 0b1ba0
entry 0b1bd0
entry 0b1c10
entry 0b1c80
entry 0b1cf0
entry 0b2430
entry 0b2490
entry 0b2be0
entry 0b2c40
entry 0b3390
entry 0b33e0
entry 0b3440
entry 0b3470
entry 0b3760
entry 0b3780
entry 0b37b0
entry 0b3820
entry 0b3850
entry 0b3a40
entry 0b3a70
entry 0b3ae0
entry 0b3b10
entry 0b3b90
entry 0b3bf0
entry 0b3c50
entry 0b3c90
entry 0b3cd0
entry 0b3d10
entry 0b3e10
entry 0b3ef0
entry 0b3fb0
entry 0b4110
entry 0b4160
entry 0b41f0
entry 0b4230
entry 0b43a0
entry 0b43d0
entry 0b44a0
entry 0b4500
entry 0b45a0
entry 0b4660
entry 0b46c0
entry 0b4700
entry 0b4890
entry 0b8320
entry 0b8590
entry 0b8760
entry 0b88c0
entry 0b8a20
entry 0b8e90
entry 0b9430
entry 0b94a0
entry 0b9560
entry 0b9680
entry 0b96b0
entry 0b9730
entry 0b9830
entry 0b9970
entry 0b9a90
entry 0b9ad0
entry 0b9c00
entry 0b9d20
entry 0b9db0
entry 0b9eb0
entry 0b9fb0
entry 0ba0d0
entry 0ba160
entry 0ba290
entry 0ba3b0
entry 0ba440
entry 0ba540
entry 0ba660
entry 0ba6f0
entry 0ba7f0
entry 0ba910
entry 0baa20
entry 0bab50
entry 0bac90
entry 0badb0
entry 0baf90
entry 0bb010
entry 0bb180
entry 0bb1c0
entry 0bb270
entry 0be090
entry 0c26a0
entry 0c26d0
entry 0c7260
entry 0c72f0
entry 016bd0
entry 016bf4
entry 01ae04
entry 01ae08
entry 01ae40
entry 01ae88
entry 01aed0
entry 01af18
entry 01af60
entry 01afa8
entry 01aff0
entry 01b038
entry 01b080
entry 01b0c8
entry 01b82c
entry 01b840
entry 01b848
entry 01ba9c
entry 026eb4
entry 026eec
entry 026f44
entry 0273d4
entry 0273e8
entry 03e154
entry 03e160
entry 03e1d0
entry 03e1d8
entry 04c1a8
entry 04c294
entry 04c484
entry 04c570
entry 04ce34
entry 04cf20
entry 04cfb0
entry 04cfc0
entry 04cfd0
entry 04cff8
entry 04d008
entry 04d230
entry 04d31c
entry 04d6bc
entry 04d7a8
entry 04db80
entry 04dc6c
entry 04de50
entry 04de60
entry 04de88
entry 04de98
entry 04def0
entry 04df00
entry 065430
entry 065438
entry 065440
entry 065448
entry 065450
entry 065458
entry 065710
entry 065730
entry 065744
entry 065768
entry 065788
entry 065798
entry 0679d0
entry 0679e8
entry 067a00
entry 067a18
entry 067a3c
entry 067a7c
entry 067abc
entry 067afc
entry 06acdc
entry 06ace4
entry 06acec
entry 06acf4
entry 06acfc
entry 06ad04
entry 06ad0c
entry 06ad14
entry 06ad1c
entry 06ad24
entry 06b4ac
entry 06b4b4
entry 06b4bc
entry 06b4c4
entry 06b4cc
entry 06b4d4
entry 06b4dc
entry 06b4e4
entry 06b4ec
entry 06b4f4
entry 06b8b4
entry 06b8bc
entry 06b8c4
entry 06b8cc
entry 06b8d4
entry 06b8dc
entry 06b8e4
entry 06b8ec
entry 06b8f4
entry 06b8fc
entry 06bd58
entry 06bd60
entry 06bd68
entry 06bd70
entry 06bd78
entry 06bd80
entry 06bd88
entry 06bd90
entry 06bd98
entry 06bda0
entry 06cba8
entry 06cbb0
entry 06cbb8
entry 06cbc0
entry 06cbc8
entry 06cbd0
entry 06cbd8
entry 06cbe0
entry 06cbe8
entry 06cbf0
entry 06d464
entry 06d46c
entry 06d474
entry 06d47c
entry 06d484
entry 06d48c
entry 06d494
entry 06d49c
entry 06d4a4
entry 06d4ac
entry 06d730
entry 06d738
entry 06d740
entry 06d748
entry 06d750
entry 06d758
entry 06d760
entry 06d768
entry 06d770
entry 06d778
entry 072660
entry 072674
entry 072698
entry 0726ac
entry 0726fc
entry 07302c
entry 073040
entry 0732dc
entry 073418
entry 0734e4
entry 075424
entry 07542c
entry 075434
entry 07543c
entry 0788b4
entry 0788bc
entry 0788c8
entry 0788d4
entry 0788e0
entry 0788ec
entry 0788f8
entry 089be0
entry 089c14
entry 089c4c
entry 09d4a0
entry 09d4cc
entry 09d4e0
entry 09d4f0
entry 09d504
entry 09d514
entry 09d524
entry 09d554
entry 09d584
entry 09d5a8
entry 09d5cc
entry 09d5f0
entry 09d614
entry 09d638
entry 0a0dfc
entry 0a0e68
entry 0a0f78
entry 0a0ffc
entry 0a1040
entry 0a10e0
entry 0a545c
entry 0a54c0
entry 0a54cc
entry 0a54f8
entry 0a5500
entry 0a552c
entry 0a5558
entry 0a5584
entry 0a55b0
entry 0a5608
entry 0a5634
entry 0a5660
entry 0a79ac
entry 0a7ad0
entry 0a7b74
entry 0a7bbc
entry 0a7c38
entry 0a7c94
entry 0a7db4
entry 0a7dfc
entry 0a7ec0
entry 0aa50c
entry 0aa518
entry 0aa524
entry 0aa530
entry 0aa53c
entry 0aa548
entry 0aa554
entry 0aa560
entry 0aa56c
entry 0aa578
entry 0aa584
entry 0aa590
entry 0aa59c
entry 0aa5a8
entry 0aa5b4
entry 0aa5c0
entry 0aa5cc
entry 0aa5d8
entry 0aa5e4
entry 0aa5f0
entry 0aa5fc
entry 0aa608
entry 0aa614
entry 0aa620
entry 0aa62c
entry 0aa638
entry 0aa644
entry 0aa650
entry 0aa65c
entry 0aa668
entry 0aa674
entry 0aa680
entry 0aa68c
entry 0aa698
entry 0aa6a4
entry 0aa6b0
entry 0aa6bc
entry 0aa6c8
entry 0aa6d4
entry 0aa6e0
entry 0aa944
entry 0aa950
entry 0aa95c
entry 0aa968
entry 0aa974
entry 0aa980
entry 0aa98c
entry 0aa998
entry 0aa9a4
entry 0aa9b0
entry 0aa9bc
entry 0aa9c8
entry 0aa9d4
entry 0aa9e0
entry 0aa9ec
entry 0aa9f8
entry 0aaa04
entry 0aaa10
entry 0aaa1c
entry 0aaa28
entry 0aaa34
entry 0aaa40
entry 0aaa4c
entry 0aaa58
entry 0aaa64
entry 0aaa70
entry 0aaa7c
entry 0aaa88
entry 0aaa94
entry 0aaaa0
entry 0aaaac
entry 0aaab8
entry 0aaac4
entry 0aaad0
entry 0aaadc
entry 0aaae8
entry 0aaaf4
entry 0aab00
entry 0adf28
entry 0adf34
entry 0adf90
entry 0adf9c
entry 0adfd8
entry 0adff8
entry 0ae054
entry 0ae074
entry 0aec60
entry 0aec70
entry 0aeca4
entry 0aece0
entry 0aed08
entry 0aed4c
entry 0aed80
entry 0aedbc
entry 0aede4
entry 0b1944
entry 0b196c
entry 0b1994
entry 0b19bc
entry 0b19e4
entry 0b1a0c
entry 0b1a34
entry 0b1a5c
entry 0b1a84
entry 0b1aac
edge 00142c 016b30
edge 00142c 017390
edge 00142c 026cd0
edge 001658 026cb0
edge 001658 028120
edge 001658 028130
edge 001658 028140
edge 001658 0281b0
edge 001658 0281f0
edge 001658 02ab70
edge 001658 02ab80
edge 001658 02c0d0
edge 001658 02c100
edge 001658 02c110
edge 001658 02c150
edge 001658 02c160
edge 001658 097360
edge 001658 097370
edge 001658 097380
edge 001658 0973a0
edge 001658 097480
edge 001658 097550
edge 001658 097620
edge 001658 097700
edge 001658 0b11b0
edge 001658 0b11e0
edge 001658 0b11f0
edge 001658 0b1200
edge 001658 0b1210
edge 001658 0b8e90
edge 001730 001650
edge 001730 0017d0
edge 001730 001b70
edge 001730 015160
edge 001730 0206c0
edge 001730 0208c0
edge 001730 026de0
edge 001730 027320
edge 001730 027330
edge 001730 0282f0
edge 001730 028470
edge 001730 028510
edge 001730 028730
edge 001730 028980
edge 001730 029920
edge 001730 029b30
edge 001730 029b50
edge 001730 029cc0
edge 001730 029ce0
edge 001730 029d40
edge 001730 02b4d0
edge 001730 02b8b0
edge 001730 02bf10
edge 001730 02c290
edge 001730 02c430
edge 001730 02cdc0
edge 001730 02ce40
edge 001730 039940
edge 001730 039a10
edge 001730 03e470
edge 001730 03f280
edge 001730 040250
edge 001730 040330
edge 001730 0579f0
edge 001730 05a350
edge 001730 05a6d0
edge 001730 05e680
edge 001730 05ede0
edge 001730 05ee10
edge 001730 05ee30
edge 001730 06cf60
edge 001730 06d9f0
edge 001730 06dbd0
edge 001730 0747a0
edge 001730 078220
edge 001730 0803b0
edge 001730 0810c0
edge 001730 081320
edge 001730 081450
edge 001730 081740
edge 001730 081a50
edge 001730 081a90
edge 001730 081ad0
edge 001730 081df0
edge 001730 081e90
edge 001730 0820c0
edge 001730 089710
edge 001730 089ba0
edge 001730 08d9d0
edge 001730 08f3b0
edge 001730 08f8b0
edge 001730 08fca0
edge 001730 093770
edge 001730 094430
edge 001730 094580
edge 001730 094620
edge 001730 0946c0
edge 001730 094750
edge 001730 0947f0
edge 001730 097730
edge 001730 097ec0
edge 001730 099e40
edge 001730 099e70
edge 001730 0a2790
edge 001730 0a44c0
edge 001730 0a49c0
edge 001730 0a4a20
edge 001730 0a4aa0
edge 001730 0a4af0
edge 001730 0a4c10
edge 001730 0b1480
edge 001730 0b16b0
edge 001730 0b17d0
edge 001730 0b1b10
edge 001730 0b1b80
edge 001730 0b1c10
edge 001730 0b1cf0
edge 001730 0b2490
edge 001730 0b2c40
edge 001730 0b33e0
edge 001730 0b3470
edge 001730 0b37b0
edge 001730 0b3850
edge 001730 0b3a70
edge 001730 0b3b10
edge 001730 0b3e10
edge 001730 0b3fb0
edge 001730 0b4160
edge 001730 0b4230
edge 001730 0b43d0
edge 001730 0b46c0
edge 001730 0b9560
edge 001730 0bb010
edge 001b40 0017f0
edge 016b48 016bd0
edge 016b48 016bf4
edge 016b48 016bf8
edge 016c44 017100
edge 016c44 017290
edge 016c44 0293f0
edge 016c44 029800
edge 016c44 02aa30
edge 016c44 02bc50
edge 016c44 02bc70
edge 016c44 02c530
edge 016c44 02c680
edge 016c44 099da0
edge 016c44 099db0
edge 016c44 099e00
edge 016c44 099e20
edge 016c44 0b0f00
edge 016c44 0b0ff0
edge 016c44 0b9430
edge 016c44 0b94a0
edge 0173a0 017440
edge 0173a0 017590
edge 0173a0 0293f0
edge 0173a0 029800
edge 0173a0 02aa30
edge 0173a0 02bda0
edge 0173a0 02bde0
edge 0173a0 0b0f00
edge 0173a0 0b0ff0
edge 01add0 01ae04
edge 01add0 01ae08
edge 01add0 01ae40
edge 01add0 01ae88
edge 01add0 01aed0
edge 01add0 01af18
edge 01add0 01af60
edge 01add0 01afa8
edge 01add0 01aff0
edge 01add0 01b038
edge 01add0 01b080
edge 01add0 01b0c8
edge 01b814 01b82c
edge 01b814 01b840
edge 01b814 01b848
edge 01b814 01ba9c
edge 01b814 01baa8
edge 01cb98 014310
edge 01cb98 014370
edge 01cb98 014380
edge 01cb98 014390
edge 01cb98 01bcb0
edge 01cb98 01bf40
edge 01cb98 01bfe0
edge 026ce0 026cf0
edge 026ce0 026d60
edge 026e0c 026eb4
edge 026e0c 026eec
edge 026e0c 026f44
edge 026e0c 02702c
edge 027354 0273d4
edge 027354 0273e8
edge 027354 027428
edge 02b4e8 096350
edge 02b8c8 096350
edge 036928 03a160
edge 036958 036480
edge 036958 03a0b0
edge 036958 03a300
edge 036970 0365a0
edge 036970 03a0b0
edge 036970 03a230
edge 0369b0 039f80
edge 0369e0 035da0
edge 0369e0 036340
edge 0369e0 039e80
edge 0369f8 036070
edge 0369f8 036200
edge 0369f8 039e80
edge 037b14 042ae0
edge 037b14 042b30
edge 037b14 042c10
edge 037b14 042df0
edge 037b14 042fe0
edge 037b14 043290
edge 037b14 043370
edge 037b14 043580
edge 037b14 043610
edge 037b14 043ba0
edge 037b14 043d40
edge 037b14 043e50
edge 037b14 044560
edge 037b14 044680
edge 037b14 0447a0
edge 037b14 044970
edge 037b14 0469b0
edge 037b14 046d00
edge 037b14 0470a0
edge 037b14 0470d0
edge 037b14 0472a0
edge 037b14 047410
edge 037b14 0478b0
edge 037b14 047a40
edge 037b14 047df0
edge 037b14 047e20
edge 037b14 048030
edge 037b14 048200
edge 037b14 048260
edge 037b14 048300
edge 037b14 0484a0
edge 037b14 0484f0
edge 037b14 0485c0
edge 037b14 048720
edge 037b14 048cb0
edge 037b14 048d60
edge 037b14 048dd0
edge 037b14 048f10
edge 037b14 049000
edge 037b14 0490b0
edge 037b14 0491b0
edge 037b14 049270
edge 037b14 049350
edge 037b14 0493c0
edge 037b14 049570
edge 037b14 04a0a0
edge 037b14 04a210
edge 037b14 04a960
edge 037b14 04aaa0
edge 037b14 04afa0
edge 037b14 04bad0
edge 037b14 04c2d0
edge 037b14 04cc70
edge 037b14 04d430
edge 037b14 04d4f0
edge 037b14 04e050
edge 037b14 04e700
edge 037b14 04e8d0
edge 037b14 04e920
edge 037b14 04ebb0
edge 037b14 04ec50
edge 037b14 04f650
edge 037b14 04f8d0
edge 037b14 04fcd0
edge 037b14 04fde0
edge 037b14 051f50
edge 037b14 052200
edge 037d44 036750
edge 037fd0 07b8e0
edge 037fd0 07b8f0
edge 037fd0 07ba30
edge 037fd0 07bb70
edge 037fd0 07bcc0
edge 037fd0 07bd50
edge 037fd0 07bd60
edge 037fd0 07be10
edge 037fd0 07be20
edge 037fd0 07be40
edge 037fd0 07be60
edge 037fd0 07be70
edge 037fd0 07be90
edge 037fd0 07beb0
edge 037fd0 07bec0
edge 037fd0 07bed0
edge 037fd0 07bef0
edge 037fd0 07bf00
edge 037fd0 07bf10
edge 037fd0 07bf50
edge 037fd0 07bfa0
edge 037fd0 07ea90
edge 037fd0 07eaa0
edge 038328 036750
edge 0390b0 042ae0
edge 0390b0 047df0
edge 0390b0 047e20
edge 039168 036750
edge 03994c 037670
edge 03994c 038500
edge 03994c 038510
edge 03994c 038690
edge 039a28 037670
edge 039a28 037f90
edge 039a28 038a60
edge 039a28 038b40
edge 039a28 038da0
edge 039a28 038e60
edge 039a28 038f20
edge 039a28 039350
edge 039a44 037670
edge 039a44 037f90
edge 039a44 038a60
edge 039a44 038da0
edge 039a44 038f20
edge 039a44 039350
edge 03e11c 03e154
edge 03e11c 03e160
edge 03e11c 03e16c
edge 03e190 03e1d0
edge 03e190 03e1d8
edge 03e190 03e1e0
edge 03e468 0925f0
edge 03e468 0927d0
edge 03e468 0928b0
edge 04366c 03f400
edge 043bcc 03f570
edge 043d68 03f400
edge 043e78 03f570
edge 0482bc 03f400
edge 0485f4 03f400
edge 048754 03f400
edge 048774 03f570
edge 048ce4 03f400
edge 04c048 04c1a8
edge 04c048 04c1ac
edge 04c1ec 04c294
edge 04c1ec 04c2a4
edge 04c324 04c484
edge 04c324 04c488
edge 04c4c8 04c570
edge 04c4c8 04c580
edge 04ccd4 04ce34
edge 04ccd4 04ce38
edge 04ce78 04cf20
edge 04ce78 04cf30
edge 04cf78 04cfb0
edge 04cf78 04cfc0
edge 04cf78 04cfd0
edge 04cf78 04cff8
edge 04cf78 04d008
edge 04cf78 04d020
edge 04d0d0 04d230
edge 04d0d0 04d234
edge 04d274 04d31c
edge 04d274 04d32c
edge 04d55c 04d6bc
edge 04d55c 04d6c0
edge 04d700 04d7a8
edge 04d700 04d7b8
edge 04da20 04db80
edge 04da20 04db84
edge 04dbc4 04dc6c
edge 04dbc4 04dc7c
edge 04dda8 04de50
edge 04dda8 04de60
edge 04dda8 04de88
edge 04dda8 04de98
edge 04dda8 04def0
edge 04dda8 04df00
edge 04dda8 04df30
edge 04ebe4 03f400
edge 04ec84 03f400
edge 04fcf8 03f570
edge 04fe0c 03f570
edge 059cf4 057f80
edge 059cf4 058d30
edge 059cf4 058da0
edge 059f34 057f80
edge 05a420 059b20
edge 05a420 059ef0
edge 065320 0a9680
edge 065320 0a9770
edge 065320 0a98c0
edge 065320 0a9a40
edge 065370 064290
edge 065370 0646d0
edge 065370 0a0d90
edge 065370 0a1440
edge 065370 0a4c70
edge 065370 0a5800
edge 065370 0a61c0
edge 065370 0a63c0
edge 065370 0a6ae0
edge 065370 0a6e00
edge 065370 0a71b0
edge 065370 0a7810
edge 065370 0a7920
edge 065370 0a84e0
edge 065370 0a9300
edge 06540c 065430
edge 06540c 065438
edge 06540c 065440
edge 06540c 065448
edge 06540c 065450
edge 06540c 065458
edge 0656f0 065710
edge 0656f0 065730
edge 0656f0 065744
edge 0656f0 065768
edge 0656f0 065788
edge 0656f0 065798
edge 0656f0 0657b0
edge 0679a0 0679d0
edge 0679a0 0679e8
edge 0679a0 067a00
edge 0679a0 067a18
edge 0679a0 067a3c
edge 0679a0 067a7c
edge 0679a0 067abc
edge 0679a0 067afc
edge 0698fc 067740
edge 0698fc 0677c0
edge 0698fc 0677f0
edge 0698fc 067800
edge 0698fc 067980
edge 0698fc 067b30
edge 06abec 06acdc
edge 06abec 06ace4
edge 06abec 06acec
edge 06abec 06acf4
edge 06abec 06acfc
edge 06abec 06ad04
edge 06abec 06ad0c
edge 06abec 06ad14
edge 06abec 06ad1c
edge 06abec 06ad24
edge 06abec 06ad2c
edge 06b3b4 06b4ac
edge 06b3b4 06b4b4
edge 06b3b4 06b4bc
edge 06b3b4 06b4c4
edge 06b3b4 06b4cc
edge 06b3b4 06b4d4
edge 06b3b4 06b4dc
edge 06b3b4 06b4e4
edge 06b3b4 06b4ec
edge 06b3b4 06b4f4
edge 06b3b4 06b4fc
edge 06b7bc 06b8b4
edge 06b7bc 06b8bc
edge 06b7bc 06b8c4
edge 06b7bc 06b8cc
edge 06b7bc 06b8d4
edge 06b7bc 06b8dc
edge 06b7bc 06b8e4
edge 06b7bc 06b8ec
edge 06b7bc 06b8f4
edge 06b7bc 06b8fc
edge 06b7bc 06b904
edge 06bc60 06bd58
edge 06bc60 06bd60
edge 06bc60 06bd68
edge 06bc60 06bd70
edge 06bc60 06bd78
edge 06bc60 06bd80
edge 06bc60 06bd88
edge 06bc60 06bd90
edge 06bc60 06bd98
edge 06bc60 06bda0
edge 06bc60 06bda8
edge 06cab0 06cba8
edge 06cab0 06cbb0
edge 06cab0 06cbb8
edge 06cab0 06cbc0
edge 06cab0 06cbc8
edge 06cab0 06cbd0
edge 06cab0 06cbd8
edge 06cab0 06cbe0
edge 06cab0 06cbe8
edge 06cab0 06cbf0
edge 06cab0 06cbf8
edge 06d36c 06d464
edge 06d36c 06d46c
edge 06d36c 06d474
edge 06d36c 06d47c
edge 06d36c 06d484
edge 06d36c 06d48c
edge 06d36c 06d494
edge 06d36c 06d49c
edge 06d36c 06d4a4
edge 06d36c 06d4ac
edge 06d36c 06d4b4
edge 06d640 06d730
edge 06d640 06d738
edge 06d640 06d740
edge 06d640 06d748
edge 06d640 06d750
edge 06d640 06d758
edge 06d640 06d760
edge 06d640 06d768
edge 06d640 06d770
edge 06d640 06d778
edge 06d640 06d780
edge 06da38 068210
edge 06da38 068780
edge 06da38 068990
edge 06da38 068b70
edge 06da38 069750
edge 06da38 069760
edge 06da38 0698e0
edge 06da38 069930
edge 06da38 06a120
edge 06da38 06a320
edge 06da38 06a8c0
edge 06da38 06a8d0
edge 06da5c 068210
edge 06da5c 0682f0
edge 06da5c 068780
edge 06da5c 068990
edge 06da5c 069750
edge 06da5c 069760
edge 06da5c 0698e0
edge 06da5c 069930
edge 06da5c 06a120
edge 06da5c 06a320
edge 06da5c 06a8c0
edge 06da5c 06a8d0
edge 06da5c 06a8e0
edge 0725c0 072660
edge 0725c0 072674
edge 0725c0 072698
edge 0725c0 0726ac
edge 0725c0 0726fc
edge 0725c0 07273c
edge 072f8c 07302c
edge 072f8c 073040
edge 072f8c 0732dc
edge 072f8c 073418
edge 072f8c 0734e4
edge 072f8c 0743e8
edge 0753f4 075424
edge 0753f4 07542c
edge 0753f4 075434
edge 0753f4 07543c
edge 078894 0788b4
edge 078894 0788bc
edge 078894 0788c8
edge 078894 0788d4
edge 078894 0788e0
edge 078894 0788ec
edge 078894 0788f8
edge 0803d4 037f90
edge 0803d4 038a60
edge 0803f8 037f90
edge 0803f8 038a60
edge 0810cc 037f90
edge 0810cc 038a60
edge 089bc0 089be0
edge 089bc0 089c14
edge 089bc0 089c4c
edge 089bc0 089c8c
edge 08f25c 083a10
edge 08f288 081430
edge 08f288 0828b0
edge 08f288 082b50
edge 08f288 082bc0
edge 08f288 082ca0
edge 08f288 083050
edge 08f288 0830c0
edge 08f288 083270
edge 08f288 083600
edge 08f288 083670
edge 08f288 086f30
edge 08f288 089a10
edge 08f288 089ab0
edge 08f288 089c90
edge 08f288 08d930
edge 099cac 098d20
edge 099d54 099450
edge 099da8 099a80
edge 099db8 099e90
edge 099e08 099c20
edge 099e30 099d10
edge 099e30 099f60
edge 09a250 09a9e0
edge 09a250 09ab90
edge 09d45c 09d4a0
edge 09d45c 09d4cc
edge 09d45c 09d4e0
edge 09d45c 09d4f0
edge 09d45c 09d504
edge 09d45c 09d514
edge 09d45c 09d524
edge 09d45c 09d554
edge 09d45c 09d584
edge 09d45c 09d5a8
edge 09d45c 09d5cc
edge 09d45c 09d5f0
edge 09d45c 09d614
edge 09d45c 09d638
edge 09d45c 09d664
edge 0a0de0 0a0dfc
edge 0a0de0 0a0e68
edge 0a0de0 0a0f78
edge 0a0de0 0a0ffc
edge 0a0de0 0a1040
edge 0a0de0 0a10e0
edge 0a541c 0a545c
edge 0a541c 0a54c0
edge 0a541c 0a54cc
edge 0a541c 0a54f0
edge 0a541c 0a54f8
edge 0a541c 0a5500
edge 0a541c 0a552c
edge 0a541c 0a5558
edge 0a541c 0a5584
edge 0a541c 0a55b0
edge 0a541c 0a55dc
edge 0a541c 0a5608
edge 0a541c 0a5634
edge 0a541c 0a5660
edge 0a7984 0a79ac
edge 0a7984 0a7ad0
edge 0a7984 0a7b74
edge 0a7984 0a7bbc
edge 0a7984 0a7c38
edge 0a7984 0a7c94
edge 0a7984 0a7db4
edge 0a7984 0a7dfc
edge 0a7984 0a7ec0
edge 0aa438 0aa50c
edge 0aa438 0aa518
edge 0aa438 0aa524
edge 0aa438 0aa530
edge 0aa438 0aa53c
edge 0aa438 0aa548
edge 0aa438 0aa554
edge 0aa438 0aa560
edge 0aa438 0aa56c
edge 0aa438 0aa578
edge 0aa438 0aa584
edge 0aa438 0aa590
edge 0aa438 0aa59c
edge 0aa438 0aa5a8
edge 0aa438 0aa5b4
edge 0aa438 0aa5c0
edge 0aa438 0aa5cc
edge 0aa438 0aa5d8
edge 0aa438 0aa5e4
edge 0aa438 0aa5f0
edge 0aa438 0aa5fc
edge 0aa438 0aa608
edge 0aa438 0aa614
edge 0aa438 0aa620
edge 0aa438 0aa62c
edge 0aa438 0aa638
edge 0aa438 0aa644
edge 0aa438 0aa650
edge 0aa438 0aa65c
edge 0aa438 0aa668
edge 0aa438 0aa674
edge 0aa438 0aa680
edge 0aa438 0aa68c
edge 0aa438 0aa698
edge 0aa438 0aa6a4
edge 0aa438 0aa6b0
edge 0aa438 0aa6bc
edge 0aa438 0aa6c8
edge 0aa438 0aa6d4
edge 0aa438 0aa6e0
edge 0aa438 0aa6ec
edge 0aa870 0aa944
edge 0aa870 0aa950
edge 0aa870 0aa95c
edge 0aa870 0aa968
edge 0aa870 0aa974
edge 0aa870 0aa980
edge 0aa870 0aa98c
edge 0aa870 0aa998
edge 0aa870 0aa9a4
edge 0aa870 0aa9b0
edge 0aa870 0aa9bc
edge 0aa870 0aa9c8
edge 0aa870 0aa9d4
edge 0aa870 0aa9e0
edge 0aa870 0aa9ec
edge 0aa870 0aa9f8
edge 0aa870 0aaa04
edge 0aa870 0aaa10
edge 0aa870 0aaa1c
edge 0aa870 0aaa28
edge 0aa870 0aaa34
edge 0aa870 0aaa40
edge 0aa870 0aaa4c
edge 0aa870 0aaa58
edge 0aa870 0aaa64
edge 0aa870 0aaa70
edge 0aa870 0aaa7c
edge 0aa870 0aaa88
edge 0aa870 0aaa94
edge 0aa870 0aaaa0
edge 0aa870 0aaaac
edge 0aa870 0aaab8
edge 0aa870 0aaac4
edge 0aa870 0aaad0
edge 0aa870 0aaadc
edge 0aa870 0aaae8
edge 0aa870 0aaaf4
edge 0aa870 0aab00
edge 0aa870 0aab0c
edge 0adef4 0adf28
edge 0adef4 0adf34
edge 0adef4 0adf90
edge 0adef4 0adf9c
edge 0adef4 0adfd8
edge 0adef4 0adff8
edge 0adef4 0ae054
edge 0adef4 0ae074
edge 0adef4 0ae0d4
edge 0aec2c 0aec60
edge 0aec2c 0aec70
edge 0aec2c 0aeca4
edge 0aec2c 0aece0
edge 0aec2c 0aed08
edge 0aec2c 0aed4c
edge 0aec2c 0aed80
edge 0aec2c 0aedbc
edge 0aec2c 0aede4
edge 0aec2c 0aee24
edge 0b18ec 0b1944
edge 0b18ec 0b196c
edge 0b18ec 0b1994
edge 0b18ec 0b19bc
edge 0b18ec 0b19e4
edge 0b18ec 0b1a0c
edge 0b18ec 0b1a34
edge 0b18ec 0b1a5c
edge 0b18ec 0b1a84
edge 0b18ec 0b1aac
edge 0c736c 0c731c
)MAP";
// 2B Japan (dyndeka2b)
const char MAP_2B_JAPAN[] = R"MAP(# Mapa de código i960 para el recompilador (ports.m2, src/rec/i960_analyse.h):
# inicios de función, destinos de saltos/llamadas indirectas y llamadas que vuelven tras datos.
# Solo direcciones, nada de la ROM.
entry 000330
entry 0003a0
entry 0003e0
entry 000420
entry 000460
entry 0004a0
entry 0004e0
entry 000510
entry 000540
entry 0005c0
entry 0005f0
entry 0006b0
entry 000720
entry 000950
entry 000b10
entry 000b20
entry 000c60
entry 001300
entry 001490
entry 0014f0
entry 001650
entry 001670
entry 0017d0
entry 001800
entry 001930
entry 0019c0
entry 001ae0
entry 001b30
entry 001b70
entry 001f90
entry 0020b0
entry 0026d0
entry 0027a0
entry 002c00
entry 002ca0
entry 002e60
entry 002e80
entry 002ea0
entry 002f40
entry 002f60
entry 002fd0
entry 003000
entry 003080
entry 0030d0
entry 010dd0
entry 010e70
entry 010eb0
entry 011170
entry 011430
entry 011bd0
entry 011c20
entry 011c40
entry 011ca0
entry 011d30
entry 012210
entry 012470
entry 0124c0
entry 0126d0
entry 012860
entry 012ae0
entry 012c70
entry 012c90
entry 012cd0
entry 012d30
entry 012da0
entry 012ef0
entry 012f70
entry 012ff0
entry 0131a0
entry 0131f0
entry 013240
entry 0135d0
entry 013b00
entry 013b10
entry 013bd0
entry 013cc0
entry 013dd0
entry 013e40
entry 013e80
entry 013fa0
entry 014140
entry 014300
entry 014360
entry 014370
entry 014380
entry 014390
entry 015150
entry 0152f0
entry 015fe0
entry 0160d0
entry 0163c0
entry 0166b0
entry 016760
entry 016810
entry 016910
entry 0169f0
entry 016a30
entry 016aa0
entry 016b20
entry 016cc0
entry 016de0
entry 016f40
entry 016fe0
entry 0170f0
entry 017280
entry 017d80
entry 017f70
entry 018870
entry 018940
entry 018980
entry 018ee0
entry 019070
entry 0190e0
entry 0191e0
entry 019650
entry 019770
entry 019c00
entry 019e10
entry 019f00
entry 01a070
entry 01a0c0
entry 01a260
entry 01a3b0
entry 01a490
entry 01a500
entry 01a640
entry 01a810
entry 01aba0
entry 01ac90
entry 01acc0
entry 01ad70
entry 01b100
entry 01b1d0
entry 01b2e0
entry 01b7c0
entry 01bc10
entry 01bca0
entry 01be40
entry 01be90
entry 01bf30
entry 01bfd0
entry 01c420
entry 01c4c0
entry 01c660
entry 01c980
entry 01c9e0
entry 01ca30
entry 01cc00
entry 01cc90
entry 01cd10
entry 01cd30
entry 01cd50
entry 01cd70
entry 01cda0
entry 01cdc0
entry 01cdd0
entry 01d320
entry 01d3d0
entry 01d470
entry 01d610
entry 01d990
entry 01d9f0
entry 01dbd0
entry 01dca0
entry 01f730
entry 01f810
entry 01f8e0
entry 01f900
entry 01f990
entry 01fc60
entry 01fca0
entry 01fd10
entry 01fda0
entry 01ff30
entry 01ff80
entry 01ffd0
entry 020050
entry 0200b0
entry 0200c0
entry 020120
entry 020180
entry 020230
entry 020270
entry 0203a0
entry 020460
entry 0204c0
entry 020570
entry 020600
entry 0206b0
entry 020850
entry 0208b0
entry 020a30
entry 020aa0
entry 020bd0
entry 020cc0
entry 020d90
entry 020e40
entry 020ed0
entry 020f20
entry 020f60
entry 020fb0
entry 022110
entry 0221a0
entry 0251a0
entry 0251b0
entry 0251c0
entry 0251d0
entry 0251e0
entry 026ae0
entry 026b20
entry 026ca0
entry 026cc0
entry 026ce0
entry 026d50
entry 026db0
entry 027020
entry 0271e0
entry 027310
entry 027420
entry 027430
entry 027450
entry 0274c0
entry 027500
entry 027680
entry 027690
entry 0277a0
entry 027b20
entry 028110
entry 028120
entry 028130
entry 0281a0
entry 0281e0
entry 0282e0
entry 028430
entry 028460
entry 028500
entry 0286d0
entry 028700
entry 028720
entry 028970
entry 0290f0
entry 029340
entry 0293e0
entry 0297f0
entry 029910
entry 029af0
entry 029b20
entry 029b40
entry 029cb0
entry 029cd0
entry 029d30
entry 02aa20
entry 02ab60
entry 02ab70
entry 02ab90
entry 02acf0
entry 02b120
entry 02b310
entry 02b4c0
entry 02b700
entry 02b8a0
entry 02b980
entry 02ba60
entry 02bb00
entry 02bc40
entry 02bc60
entry 02bf00
entry 02c0c0
entry 02c0f0
entry 02c100
entry 02c140
entry 02c150
entry 02c1b0
entry 02c1d0
entry 02c280
entry 02c420
entry 02c4e0
entry 02c520
entry 02c670
entry 02cdb0
entry 02ce30
entry 02dac0
entry 02f350
entry 02f560
entry 02f8d0
entry 02fc40
entry 030000
entry 0303c0
entry 030550
entry 030760
entry 030ce0
entry 030d60
entry 030ed0
entry 030fa0
entry 031120
entry 031150
entry 0311d0
entry 031360
entry 032c30
entry 032d90
entry 032f70
entry 033f10
entry 0343f0
entry 034610
entry 034b60
entry 034e50
entry 035d90
entry 036060
entry 0361f0
entry 036330
entry 036470
entry 036590
entry 036740
entry 036b80
entry 036c70
entry 036d80
entry 036ee0
entry 037180
entry 037260
entry 037430
entry 037580
entry 037660
entry 037d90
entry 037f80
entry 0384f0
entry 038500
entry 038680
entry 038700
entry 038800
entry 038a50
entry 038b30
entry 038ba0
entry 038d90
entry 038e50
entry 038f10
entry 039340
entry 039370
entry 0395a0
entry 039630
entry 039690
entry 039760
entry 039770
entry 0397c0
entry 039930
entry 039a00
entry 039a60
entry 039b30
entry 039d00
entry 039e70
entry 039f70
entry 03a0a0
entry 03a150
entry 03a220
entry 03a2f0
entry 03a460
entry 03a560
entry 03a7c0
entry 03a7e0
entry 03a980
entry 03ab30
entry 03b140
entry 03b2a0
entry 03b570
entry 03b5f0
entry 03b650
entry 03baa0
entry 03bab0
entry 03bb90
entry 03bd70
entry 03c210
entry 03c6d0
entry 03c970
entry 03cb40
entry 03ceb0
entry 03d220
entry 03d450
entry 03d8e0
entry 03da60
entry 03dbc0
entry 03de30
entry 03df80
entry 03e460
entry 03e950
entry 03e970
entry 03ecf0
entry 03eef0
entry 03efc0
entry 03f040
entry 03f070
entry 03f0a0
entry 03f270
entry 03f3f0
entry 03f560
entry 03fc20
entry 03fd10
entry 03fee0
entry 040240
entry 040320
entry 040800
entry 040840
entry 040850
entry 040860
entry 0416c0
entry 0419a0
entry 041a20
entry 041a50
entry 041ae0
entry 041b70
entry 041b80
entry 041b90
entry 041bb0
entry 041c00
entry 042420
entry 0425c0
entry 0428d0
entry 0429f0
entry 042a70
entry 042ad0
entry 042b20
entry 042c00
entry 042de0
entry 042fd0
entry 043280
entry 043360
entry 043570
entry 043600
entry 043b90
entry 043d30
entry 043e40
entry 044550
entry 044670
entry 044790
entry 044960
entry 0469a0
entry 046cf0
entry 047090
entry 0470c0
entry 047290
entry 047400
entry 0478a0
entry 047a30
entry 047be0
entry 047de0
entry 047e10
entry 048020
entry 0481f0
entry 048250
entry 0482f0
entry 048490
entry 0484e0
entry 0485b0
entry 048710
entry 048ca0
entry 048d50
entry 048dc0
entry 048f00
entry 048ff0
entry 0490a0
entry 0491a0
entry 049260
entry 049340
entry 0493b0
entry 049560
entry 04a090
entry 04a200
entry 04a950
entry 04aa90
entry 04af90
entry 04bac0
entry 04c000
entry 04c2c0
entry 04cc60
entry 04d050
entry 04d420
entry 04d4e0
entry 04d9a0
entry 04e040
entry 04e6f0
entry 04e8c0
entry 04e910
entry 04eba0
entry 04ec40
entry 04f0f0
entry 04f640
entry 04f8c0
entry 04fcc0
entry 04fdd0
entry 051f40
entry 0521f0
entry 0536a0
entry 053720
entry 053810
entry 057580
entry 0579e0
entry 057b30
entry 057b60
entry 057c30
entry 057d80
entry 057f70
entry 058290
entry 0583d0
entry 058d20
entry 058d90
entry 059060
entry 059190
entry 0592c0
entry 059340
entry 059360
entry 059420
entry 0594d0
entry 059660
entry 059810
entry 0599a0
entry 059b10
entry 059ee0
entry 05a340
entry 05a420
entry 05a550
entry 05a6c0
entry 05b780
entry 05bb00
entry 05cf70
entry 05d230
entry 05d4d0
entry 05d5c0
entry 05dc70
entry 05df90
entry 05e450
entry 05e670
entry 05e9c0
entry 05edd0
entry 05ee00
entry 05ee20
entry 05f000
entry 05f080
entry 05f130
entry 05f450
entry 05f7e0
entry 05f810
entry 05f840
entry 05f880
entry 05f8c0
entry 05f8f0
entry 05fb60
entry 05fd80
entry 05fe80
entry 05ff70
entry 05ffd0
entry 060000
entry 060120
entry 060710
entry 060900
entry 060a10
entry 060a80
entry 060c00
entry 060c30
entry 060ca0
entry 060d30
entry 060da0
entry 060e40
entry 0614c0
entry 0614e0
entry 061500
entry 061550
entry 0619a0
entry 061d30
entry 0620c0
entry 0621f0
entry 0622d0
entry 0639f0
entry 063d90
entry 063fe0
entry 064280
entry 0644b0
entry 0648f0
entry 064e80
entry 065370
entry 0653e0
entry 0654a0
entry 0654e0
entry 065500
entry 0655b0
entry 065830
entry 065860
entry 065a00
entry 065af0
entry 065bf0
entry 065c90
entry 065d50
entry 065e70
entry 066110
entry 066130
entry 066180
entry 066250
entry 0662a0
entry 066320
entry 066450
entry 066470
entry 0665b0
entry 066700
entry 066730
entry 0667c0
entry 066830
entry 066a30
entry 066a70
entry 066bd0
entry 066d40
entry 067280
entry 067400
entry 067560
entry 0675f0
entry 067730
entry 0677b0
entry 0677e0
entry 0677f0
entry 067970
entry 067b20
entry 067bc0
entry 067d50
entry 067f70
entry 068010
entry 0680f0
entry 068200
entry 0682e0
entry 068410
entry 0684d0
entry 068510
entry 0685e0
entry 068770
entry 068980
entry 068b60
entry 069740
entry 069750
entry 0698d0
entry 069920
entry 06a110
entry 06a310
entry 06a620
entry 06a8b0
entry 06a8c0
entry 06a8d0
entry 06abc0
entry 06b240
entry 06b670
entry 06bb10
entry 06c060
entry 06c140
entry 06c310
entry 06c400
entry 06c700
entry 06c720
entry 06c950
entry 06c970
entry 06cd20
entry 06cd40
entry 06cf00
entry 06cf50
entry 06cf80
entry 06cfc0
entry 06d0f0
entry 06d9e0
entry 06db20
entry 06dbc0
entry 06dbf0
entry 06dcb0
entry 0721c0
entry 072260
entry 0722f0
entry 072400
entry 072730
entry 072770
entry 072b00
entry 0743e0
entry 074460
entry 074790
entry 074970
entry 074a10
entry 074bd0
entry 074da0
entry 074f60
entry 0751f0
entry 0753b0
entry 075440
entry 0754b0
entry 075590
entry 0757d0
entry 075920
entry 075ad0
entry 075d80
entry 075f70
entry 076200
entry 0764d0
entry 076880
entry 076c50
entry 076ce0
entry 076d40
entry 076d70
entry 076e70
entry 076f10
entry 076f60
entry 077040
entry 077cb0
entry 077dc0
entry 077e70
entry 078090
entry 078140
entry 078210
entry 078460
entry 078550
entry 0785b0
entry 078690
entry 078850
entry 078990
entry 078af0
entry 078df0
entry 078fc0
entry 079120
entry 0792f0
entry 079c70
entry 079d40
entry 07a0a0
entry 07a3c0
entry 07a730
entry 07ad60
entry 07b150
entry 07b5b0
entry 07b8d0
entry 07b8e0
entry 07ba20
entry 07bb60
entry 07bcb0
entry 07bd40
entry 07bd50
entry 07be00
entry 07be10
entry 07be30
entry 07be50
entry 07be60
entry 07be80
entry 07bea0
entry 07beb0
entry 07bec0
entry 07bee0
entry 07bef0
entry 07bf00
entry 07bf40
entry 07bf90
entry 07ea80
entry 07ea90
entry 0803a0
entry 0803f0
entry 0804c0
entry 080530
entry 080600
entry 0806a0
entry 080c30
entry 0810b0
entry 081310
entry 081420
entry 081730
entry 081a40
entry 081a80
entry 081ac0
entry 081de0
entry 081e80
entry 0820b0
entry 0828a0
entry 082b40
entry 082bb0
entry 082c90
entry 083040
entry 0830b0
entry 083260
entry 0835f0
entry 083a00
entry 086f20
entry 089700
entry 089a00
entry 089aa0
entry 089b90
entry 089c80
entry 08d920
entry 08d9c0
entry 08f200
entry 08f3a0
entry 08f8a0
entry 08fc90
entry 090600
entry 091a60
entry 091db0
entry 091f30
entry 0921e0
entry 0921f0
entry 0925e0
entry 0927c0
entry 0928a0
entry 092d00
entry 092da0
entry 092f60
entry 0933a0
entry 093760
entry 0938d0
entry 0943e0
entry 094420
entry 094570
entry 094610
entry 0946b0
entry 094740
entry 0947e0
entry 094960
entry 0949b0
entry 0949e0
entry 094bc0
entry 094e60
entry 094ed0
entry 094fb0
entry 095240
entry 0957a0
entry 096110
entry 096170
entry 096220
entry 096310
entry 096340
entry 096970
entry 096a10
entry 097020
entry 097150
entry 097350
entry 097360
entry 097370
entry 097390
entry 097470
entry 097540
entry 097610
entry 0976f0
entry 097700
entry 097720
entry 097890
entry 0978b0
entry 097db0
entry 097eb0
entry 098780
entry 098d10
entry 099440
entry 099a70
entry 099c10
entry 099d00
entry 099d90
entry 099da0
entry 099df0
entry 099e10
entry 099e30
entry 099e60
entry 099e80
entry 099f50
entry 099ff0
entry 09a230
entry 09a9d0
entry 09ab80
entry 09aec0
entry 09b350
entry 09b6b0
entry 09b9e0
entry 09be40
entry 09c2e0
entry 09c390
entry 09c910
entry 09cb60
entry 09cd00
entry 09d2d0
entry 09d410
entry 09d670
entry 09d730
entry 09de90
entry 09df60
entry 09e190
entry 09e2f0
entry 09f920
entry 09ffd0
entry 0a0220
entry 0a03e0
entry 0a0630
entry 0a0af0
entry 0a0d10
entry 0a0d80
entry 0a1160
entry 0a1360
entry 0a1430
entry 0a1580
entry 0a1770
entry 0a18c0
entry 0a1920
entry 0a1ca0
entry 0a2340
entry 0a23a0
entry 0a2400
entry 0a2780
entry 0a2910
entry 0a2bd0
entry 0a2c30
entry 0a2dd0
entry 0a2fe0
entry 0a32b0
entry 0a32d0
entry 0a3650
entry 0a3940
entry 0a3d30
entry 0a4020
entry 0a4090
entry 0a40d0
entry 0a4390
entry 0a44b0
entry 0a4680
entry 0a49b0
entry 0a4a10
entry 0a4a90
entry 0a4b90
entry 0a4c00
entry 0a4c60
entry 0a5170
entry 0a58c0
entry 0a60d0
entry 0a61b0
entry 0a62e0
entry 0a68a0
entry 0a6ad0
entry 0a6ce0
entry 0a6df0
entry 0a70b0
entry 0a71a0
entry 0a74a0
entry 0a7790
entry 0a7800
entry 0a78a0
entry 0a7910
entry 0a7f20
entry 0a84d0
entry 0a86b0
entry 0a8810
entry 0a8c30
entry 0a9290
entry 0a92f0
entry 0a9590
entry 0a9670
entry 0a9760
entry 0a98b0
entry 0a9950
entry 0a9a80
entry 0a9c80
entry 0aa0c0
entry 0aa3d0
entry 0aa820
entry 0aaca0
entry 0aaf20
entry 0aafd0
entry 0ab180
entry 0ab330
entry 0ab460
entry 0ab5d0
entry 0ab630
entry 0ab6b0
entry 0ab7d0
entry 0ab880
entry 0ab8b0
entry 0aba90
entry 0abb70
entry 0abdd0
entry 0abe80
entry 0abf30
entry 0ac020
entry 0ac110
entry 0ac210
entry 0ac270
entry 0ac310
entry 0ac520
entry 0ac820
entry 0ac940
entry 0acb30
entry 0accd0
entry 0acf50
entry 0ad960
entry 0adba0
entry 0ade10
entry 0ae1f0
entry 0ae9f0
entry 0aeb90
entry 0aef40
entry 0af790
entry 0afc90
entry 0b0d00
entry 0b0ef0
entry 0b0fe0
entry 0b11a0
entry 0b11d0
entry 0b11e0
entry 0b11f0
entry 0b1200
entry 0b1210
entry 0b1230
entry 0b1470
entry 0b1670
entry 0b16a0
entry 0b1780
entry 0b17c0
entry 0b1ad0
entry 0b1b00
entry 0b1b50
entry 0b1b70
entry 0b1b90
entry 0b1bc0
entry 0b1c00
entry 0b1c70
entry 0b1ce0
entry 0b2420
entry 0b2480
entry 0b2bd0
entry 0b2c30
entry 0b3380
entry 0b33d0
entry 0b3430
entry 0b3460
entry 0b3750
entry 0b3770
entry 0b37a0
entry 0b3810
entry 0b3840
entry 0b3a30
entry 0b3a60
entry 0b3ad0
entry 0b3b00
entry 0b3b80
entry 0b3be0
entry 0b3c40
entry 0b3c80
entry 0b3cc0
entry 0b3d00
entry 0b3e00
entry 0b3ee0
entry 0b3fa0
entry 0b4100
entry 0b4150
entry 0b41e0
entry 0b4220
entry 0b4390
entry 0b43c0
entry 0b4490
entry 0b44f0
entry 0b4590
entry 0b4650
entry 0b46b0
entry 0b46f0
entry 0b4880
entry 0b8310
entry 0b8580
entry 0b8750
entry 0b88b0
entry 0b8a10
entry 0b8e80
entry 0b9420
entry 0b9490
entry 0b9550
entry 0b9670
entry 0b96a0
entry 0b9720
entry 0b9820
entry 0b9960
entry 0b9a80
entry 0b9ac0
entry 0b9bf0
entry 0b9d10
entry 0b9da0
entry 0b9ea0
entry 0b9fa0
entry 0ba0c0
entry 0ba150
entry 0ba280
entry 0ba3a0
entry 0ba430
entry 0ba530
entry 0ba650
entry 0ba6e0
entry 0ba7e0
entry 0ba900
entry 0baa10
entry 0bab40
entry 0bac80
entry 0bada0
entry 0baf80
entry 0bb000
entry 0bb170
entry 0bb1b0
entry 0bb260
entry 0be080
entry 0c2690
entry 0c26c0
entry 0c7250
entry 0c72e0
entry 016bc0
entry 016be4
entry 01adf4
entry 01adf8
entry 01ae30
entry 01ae78
entry 01aec0
entry 01af08
entry 01af50
entry 01af98
entry 01afe0
entry 01b028
entry 01b070
entry 01b0b8
entry 01b81c
entry 01b830
entry 01b838
entry 01ba8c
entry 027104
entry 03e144
entry 03e150
entry 03e1c0
entry 03e1c8
entry 04c198
entry 04c284
entry 04c474
entry 04c560
entry 04ce24
entry 04cf10
entry 04cfa0
entry 04cfb0
entry 04cfc0
entry 04cfe8
entry 04cff8
entry 04d220
entry 04d30c
entry 04d6ac
entry 04d798
entry 04db70
entry 04dc5c
entry 04de40
entry 04de50
entry 04de78
entry 04de88
entry 04dee0
entry 04def0
entry 065420
entry 065428
entry 065430
entry 065438
entry 065440
entry 065448
entry 065700
entry 065720
entry 065734
entry 065758
entry 065778
entry 065788
entry 0679c0
entry 0679d8
entry 0679f0
entry 067a08
entry 067a2c
entry 067a6c
entry 067aac
entry 067aec
entry 06accc
entry 06acd4
entry 06acdc
entry 06ace4
entry 06acec
entry 06acf4
entry 06acfc
entry 06ad04
entry 06ad0c
entry 06ad14
entry 06b49c
entry 06b4a4
entry 06b4ac
entry 06b4b4
entry 06b4bc
entry 06b4c4
entry 06b4cc
entry 06b4d4
entry 06b4dc
entry 06b4e4
entry 06b8a4
entry 06b8ac
entry 06b8b4
entry 06b8bc
entry 06b8c4
entry 06b8cc
entry 06b8d4
entry 06b8dc
entry 06b8e4
entry 06b8ec
entry 06bd48
entry 06bd50
entry 06bd58
entry 06bd60
entry 06bd68
entry 06bd70
entry 06bd78
entry 06bd80
entry 06bd88
entry 06bd90
entry 06cb98
entry 06cba0
entry 06cba8
entry 06cbb0
entry 06cbb8
entry 06cbc0
entry 06cbc8
entry 06cbd0
entry 06cbd8
entry 06cbe0
entry 06d454
entry 06d45c
entry 06d464
entry 06d46c
entry 06d474
entry 06d47c
entry 06d484
entry 06d48c
entry 06d494
entry 06d49c
entry 06d720
entry 06d728
entry 06d730
entry 06d738
entry 06d740
entry 06d748
entry 06d750
entry 06d758
entry 06d760
entry 06d768
entry 072650
entry 072664
entry 072688
entry 07269c
entry 0726ec
entry 07301c
entry 073030
entry 0732cc
entry 073408
entry 0734d4
entry 075414
entry 07541c
entry 075424
entry 07542c
entry 0788a4
entry 0788ac
entry 0788b8
entry 0788c4
entry 0788d0
entry 0788dc
entry 0788e8
entry 089bd0
entry 089c04
entry 089c3c
entry 09d490
entry 09d4bc
entry 09d4d0
entry 09d4e0
entry 09d4f4
entry 09d504
entry 09d514
entry 09d544
entry 09d574
entry 09d598
entry 09d5bc
entry 09d5e0
entry 09d604
entry 09d628
entry 0a0dec
entry 0a0e58
entry 0a0f68
entry 0a0fec
entry 0a1030
entry 0a10d0
entry 0a544c
entry 0a54b0
entry 0a54bc
entry 0a54e8
entry 0a54f0
entry 0a551c
entry 0a5548
entry 0a5574
entry 0a55a0
entry 0a55f8
entry 0a5624
entry 0a5650
entry 0a799c
entry 0a7ac0
entry 0a7b64
entry 0a7bac
entry 0a7c28
entry 0a7c84
entry 0a7da4
entry 0a7dec
entry 0a7eb0
entry 0aa4fc
entry 0aa508
entry 0aa514
entry 0aa520
entry 0aa52c
entry 0aa538
entry 0aa544
entry 0aa550
entry 0aa55c
entry 0aa568
entry 0aa574
entry 0aa580
entry 0aa58c
entry 0aa598
entry 0aa5a4
entry 0aa5b0
entry 0aa5bc
entry 0aa5c8
entry 0aa5d4
entry 0aa5e0
entry 0aa5ec
entry 0aa5f8
entry 0aa604
entry 0aa610
entry 0aa61c
entry 0aa628
entry 0aa634
entry 0aa640
entry 0aa64c
entry 0aa658
entry 0aa664
entry 0aa670
entry 0aa67c
entry 0aa688
entry 0aa694
entry 0aa6a0
entry 0aa6ac
entry 0aa6b8
entry 0aa6c4
entry 0aa6d0
entry 0aa934
entry 0aa940
entry 0aa94c
entry 0aa958
entry 0aa964
entry 0aa970
entry 0aa97c
entry 0aa988
entry 0aa994
entry 0aa9a0
entry 0aa9ac
entry 0aa9b8
entry 0aa9c4
entry 0aa9d0
entry 0aa9dc
entry 0aa9e8
entry 0aa9f4
entry 0aaa00
entry 0aaa0c
entry 0aaa18
entry 0aaa24
entry 0aaa30
entry 0aaa3c
entry 0aaa48
entry 0aaa54
entry 0aaa60
entry 0aaa6c
entry 0aaa78
entry 0aaa84
entry 0aaa90
entry 0aaa9c
entry 0aaaa8
entry 0aaab4
entry 0aaac0
entry 0aaacc
entry 0aaad8
entry 0aaae4
entry 0aaaf0
entry 0adf18
entry 0adf24
entry 0adf80
entry 0adf8c
entry 0adfc8
entry 0adfe8
entry 0ae044
entry 0ae064
entry 0aec50
entry 0aec60
entry 0aec94
entry 0aecd0
entry 0aecf8
entry 0aed3c
entry 0aed70
entry 0aedac
entry 0aedd4
entry 0b1934
entry 0b195c
entry 0b1984
entry 0b19ac
entry 0b19d4
entry 0b19fc
entry 0b1a24
entry 0b1a4c
entry 0b1a74
entry 0b1a9c
edge 00142c 016b20
edge 00142c 026cc0
edge 00142c 027430
edge 001658 026ca0
edge 001658 027420
edge 001658 028110
edge 001658 028120
edge 001658 028130
edge 001658 0281a0
edge 001658 0281e0
edge 001658 02ab60
edge 001658 02ab70
edge 001658 02c0c0
edge 001658 02c0f0
edge 001658 02c100
edge 001658 02c140
edge 001658 02c150
edge 001658 097350
edge 001658 097360
edge 001658 097370
edge 001658 097390
edge 001658 097470
edge 001658 097540
edge 001658 097610
edge 001658 0976f0
edge 001658 0b11a0
edge 001658 0b11d0
edge 001658 0b11e0
edge 001658 0b11f0
edge 001658 0b1200
edge 001658 0b8e80
edge 001730 001650
edge 001730 0017d0
edge 001730 001b70
edge 001730 015150
edge 001730 0206b0
edge 001730 0208b0
edge 001730 027020
edge 001730 027310
edge 001730 027680
edge 001730 0282e0
edge 001730 028460
edge 001730 028500
edge 001730 028720
edge 001730 028970
edge 001730 029910
edge 001730 029b20
edge 001730 029b40
edge 001730 029cb0
edge 001730 029cd0
edge 001730 029d30
edge 001730 02b4c0
edge 001730 02b8a0
edge 001730 02bf00
edge 001730 02c280
edge 001730 02c420
edge 001730 02cdb0
edge 001730 02ce30
edge 001730 039930
edge 001730 039a00
edge 001730 03e460
edge 001730 03f270
edge 001730 040240
edge 001730 040320
edge 001730 0579e0
edge 001730 05a340
edge 001730 05a6c0
edge 001730 05e670
edge 001730 05edd0
edge 001730 05ee00
edge 001730 05ee20
edge 001730 06cf50
edge 001730 06d9e0
edge 001730 06dbc0
edge 001730 074790
edge 001730 078210
edge 001730 0803a0
edge 001730 0810b0
edge 001730 081310
edge 001730 081730
edge 001730 081a40
edge 001730 081a80
edge 001730 081ac0
edge 001730 081de0
edge 001730 081e80
edge 001730 0820b0
edge 001730 089700
edge 001730 089b90
edge 001730 08d9c0
edge 001730 08f3a0
edge 001730 08f8a0
edge 001730 08fc90
edge 001730 093760
edge 001730 094420
edge 001730 094570
edge 001730 094610
edge 001730 0946b0
edge 001730 094740
edge 001730 0947e0
edge 001730 097720
edge 001730 097eb0
edge 001730 099e30
edge 001730 099e60
edge 001730 0a2780
edge 001730 0a44b0
edge 001730 0a49b0
edge 001730 0a4a10
edge 001730 0a4a90
edge 001730 0a4b90
edge 001730 0a4c00
edge 001730 0b1470
edge 001730 0b16a0
edge 001730 0b17c0
edge 001730 0b1b00
edge 001730 0b1b70
edge 001730 0b1c00
edge 001730 0b1ce0
edge 001730 0b2480
edge 001730 0b2c30
edge 001730 0b33d0
edge 001730 0b3460
edge 001730 0b37a0
edge 001730 0b3840
edge 001730 0b3a60
edge 001730 0b3b00
edge 001730 0b3e00
edge 001730 0b3fa0
edge 001730 0b4150
edge 001730 0b4220
edge 001730 0b43c0
edge 001730 0b46b0
edge 001730 0b9550
edge 001730 0bb000
edge 001b40 0017f0
edge 016b38 016bc0
edge 016b38 016be4
edge 016b38 016be8
edge 016c34 0170f0
edge 016c34 017280
edge 016c34 0293e0
edge 016c34 0297f0
edge 016c34 02aa20
edge 016c34 02bc40
edge 016c34 02bc60
edge 016c34 02c520
edge 016c34 02c670
edge 016c34 099d90
edge 016c34 099da0
edge 016c34 099df0
edge 016c34 099e10
edge 016c34 0b0ef0
edge 016c34 0b0fe0
edge 016c34 0b9420
edge 016c34 0b9490
edge 01adc0 01adf4
edge 01adc0 01adf8
edge 01adc0 01ae30
edge 01adc0 01ae78
edge 01adc0 01aec0
edge 01adc0 01af08
edge 01adc0 01af50
edge 01adc0 01af98
edge 01adc0 01afe0
edge 01adc0 01b028
edge 01adc0 01b070
edge 01adc0 01b0b8
edge 01b804 01b81c
edge 01b804 01b830
edge 01b804 01b838
edge 01b804 01ba8c
edge 01b804 01ba98
edge 01cb88 014300
edge 01cb88 014360
edge 01cb88 014370
edge 01cb88 014380
edge 01cb88 01bca0
edge 01cb88 01bf30
edge 01cb88 01bfd0
edge 026cd0 026ce0
edge 026cd0 026d50
edge 027048 027104
edge 027048 027194
edge 027048 0271d4
edge 027440 027450
edge 027440 0274c0
edge 02b4d8 096340
edge 02b8b8 096340
edge 036918 03a150
edge 036948 036470
edge 036948 03a0a0
edge 036948 03a2f0
edge 036960 036590
edge 036960 03a0a0
edge 036960 03a220
edge 0369a0 039f70
edge 0369d0 035d90
edge 0369d0 036330
edge 0369d0 039e70
edge 0369e8 036060
edge 0369e8 0361f0
edge 0369e8 039e70
edge 037b04 042ad0
edge 037b04 042b20
edge 037b04 042c00
edge 037b04 042de0
edge 037b04 042fd0
edge 037b04 043280
edge 037b04 043360
edge 037b04 043570
edge 037b04 043600
edge 037b04 043b90
edge 037b04 043d30
edge 037b04 043e40
edge 037b04 044550
edge 037b04 044670
edge 037b04 044790
edge 037b04 044960
edge 037b04 0469a0
edge 037b04 046cf0
edge 037b04 047090
edge 037b04 0470c0
edge 037b04 047290
edge 037b04 047400
edge 037b04 0478a0
edge 037b04 047a30
edge 037b04 047de0
edge 037b04 047e10
edge 037b04 048020
edge 037b04 0481f0
edge 037b04 048250
edge 037b04 0482f0
edge 037b04 048490
edge 037b04 0484e0
edge 037b04 0485b0
edge 037b04 048710
edge 037b04 048ca0
edge 037b04 048d50
edge 037b04 048dc0
edge 037b04 048f00
edge 037b04 048ff0
edge 037b04 0490a0
edge 037b04 0491a0
edge 037b04 049260
edge 037b04 049340
edge 037b04 0493b0
edge 037b04 049560
edge 037b04 04a090
edge 037b04 04a200
edge 037b04 04a950
edge 037b04 04aa90
edge 037b04 04af90
edge 037b04 04bac0
edge 037b04 04c2c0
edge 037b04 04cc60
edge 037b04 04d420
edge 037b04 04d4e0
edge 037b04 04e040
edge 037b04 04e6f0
edge 037b04 04e8c0
edge 037b04 04e910
edge 037b04 04eba0
edge 037b04 04ec40
edge 037b04 04f640
edge 037b04 04f8c0
edge 037b04 04fcc0
edge 037b04 04fdd0
edge 037b04 051f40
edge 037b04 0521f0
edge 037d34 036740
edge 037fc0 07b8d0
edge 037fc0 07b8e0
edge 037fc0 07ba20
edge 037fc0 07bb60
edge 037fc0 07bcb0
edge 037fc0 07bd40
edge 037fc0 07bd50
edge 037fc0 07be00
edge 037fc0 07be10
edge 037fc0 07be30
edge 037fc0 07be50
edge 037fc0 07be60
edge 037fc0 07be80
edge 037fc0 07bea0
edge 037fc0 07beb0
edge 037fc0 07bec0
edge 037fc0 07bee0
edge 037fc0 07bef0
edge 037fc0 07bf00
edge 037fc0 07bf40
edge 037fc0 07bf90
edge 037fc0 07ea80
edge 037fc0 07ea90
edge 038318 036740
edge 0390a0 042ad0
edge 0390a0 047de0
edge 0390a0 047e10
edge 039158 036740
edge 03993c 037660
edge 03993c 0384f0
edge 03993c 038500
edge 03993c 038680
edge 039a18 037660
edge 039a18 037f80
edge 039a18 038a50
edge 039a18 038b30
edge 039a18 038d90
edge 039a18 038e50
edge 039a18 038f10
edge 039a18 039340
edge 039a34 037660
edge 039a34 037f80
edge 039a34 038a50
edge 039a34 038d90
edge 039a34 038f10
edge 039a34 039340
edge 03e10c 03e144
edge 03e10c 03e150
edge 03e10c 03e15c
edge 03e180 03e1c0
edge 03e180 03e1c8
edge 03e180 03e1d0
edge 03e458 0925e0
edge 03e458 0927c0
edge 03e458 0928a0
edge 04365c 03f3f0
edge 043bbc 03f560
edge 043d58 03f3f0
edge 043e68 03f560
edge 0482ac 03f3f0
edge 0485e4 03f3f0
edge 048744 03f3f0
edge 048764 03f560
edge 048cd4 03f3f0
edge 04c038 04c198
edge 04c038 04c19c
edge 04c1dc 04c284
edge 04c1dc 04c294
edge 04c314 04c474
edge 04c314 04c478
edge 04c4b8 04c560
edge 04c4b8 04c570
edge 04ccc4 04ce24
edge 04ccc4 04ce28
edge 04ce68 04cf10
edge 04ce68 04cf20
edge 04cf68 04cfa0
edge 04cf68 04cfb0
edge 04cf68 04cfc0
edge 04cf68 04cfe8
edge 04cf68 04cff8
edge 04cf68 04d010
edge 04d0c0 04d220
edge 04d0c0 04d224
edge 04d264 04d30c
edge 04d264 04d31c
edge 04d54c 04d6ac
edge 04d54c 04d6b0
edge 04d6f0 04d798
edge 04d6f0 04d7a8
edge 04da10 04db70
edge 04da10 04db74
edge 04dbb4 04dc5c
edge 04dbb4 04dc6c
edge 04dd98 04de40
edge 04dd98 04de50
edge 04dd98 04de78
edge 04dd98 04de88
edge 04dd98 04dee0
edge 04dd98 04def0
edge 04dd98 04df20
edge 04ebd4 03f3f0
edge 04ec74 03f3f0
edge 04fce8 03f560
edge 04fdfc 03f560
edge 059ce4 057f70
edge 059ce4 058d20
edge 059ce4 058d90
edge 059f24 057f70
edge 05a410 059b10
edge 05a410 059ee0
edge 065310 0a9670
edge 065310 0a9760
edge 065310 0a98b0
edge 065310 0a9a30
edge 065360 064280
edge 065360 0646c0
edge 065360 0a0d80
edge 065360 0a1430
edge 065360 0a4c60
edge 065360 0a57f0
edge 065360 0a61b0
edge 065360 0a63b0
edge 065360 0a6ad0
edge 065360 0a6df0
edge 065360 0a71a0
edge 065360 0a7800
edge 065360 0a7910
edge 065360 0a84d0
edge 065360 0a92f0
edge 0653fc 065420
edge 0653fc 065428
edge 0653fc 065430
edge 0653fc 065438
edge 0653fc 065440
edge 0653fc 065448
edge 0656e0 065700
edge 0656e0 065720
edge 0656e0 065734
edge 0656e0 065758
edge 0656e0 065778
edge 0656e0 065788
edge 0656e0 0657a0
edge 067990 0679c0
edge 067990 0679d8
edge 067990 0679f0
edge 067990 067a08
edge 067990 067a2c
edge 067990 067a6c
edge 067990 067aac
edge 067990 067aec
edge 0698ec 067730
edge 0698ec 0677b0
edge 0698ec 0677e0
edge 0698ec 0677f0
edge 0698ec 067970
edge 0698ec 067b20
edge 06abdc 06accc
edge 06abdc 06acd4
edge 06abdc 06acdc
edge 06abdc 06ace4
edge 06abdc 06acec
edge 06abdc 06acf4
edge 06abdc 06acfc
edge 06abdc 06ad04
edge 06abdc 06ad0c
edge 06abdc 06ad14
edge 06abdc 06ad1c
edge 06b3a4 06b49c
edge 06b3a4 06b4a4
edge 06b3a4 06b4ac
edge 06b3a4 06b4b4
edge 06b3a4 06b4bc
edge 06b3a4 06b4c4
edge 06b3a4 06b4cc
edge 06b3a4 06b4d4
edge 06b3a4 06b4dc
edge 06b3a4 06b4e4
edge 06b3a4 06b4ec
edge 06b7ac 06b8a4
edge 06b7ac 06b8ac
edge 06b7ac 06b8b4
edge 06b7ac 06b8bc
edge 06b7ac 06b8c4
edge 06b7ac 06b8cc
edge 06b7ac 06b8d4
edge 06b7ac 06b8dc
edge 06b7ac 06b8e4
edge 06b7ac 06b8ec
edge 06b7ac 06b8f4
edge 06bc50 06bd48
edge 06bc50 06bd50
edge 06bc50 06bd58
edge 06bc50 06bd60
edge 06bc50 06bd68
edge 06bc50 06bd70
edge 06bc50 06bd78
edge 06bc50 06bd80
edge 06bc50 06bd88
edge 06bc50 06bd90
edge 06bc50 06bd98
edge 06caa0 06cb98
edge 06caa0 06cba0
edge 06caa0 06cba8
edge 06caa0 06cbb0
edge 06caa0 06cbb8
edge 06caa0 06cbc0
edge 06caa0 06cbc8
edge 06caa0 06cbd0
edge 06caa0 06cbd8
edge 06caa0 06cbe0
edge 06caa0 06cbe8
edge 06d35c 06d454
edge 06d35c 06d45c
edge 06d35c 06d464
edge 06d35c 06d46c
edge 06d35c 06d474
edge 06d35c 06d47c
edge 06d35c 06d484
edge 06d35c 06d48c
edge 06d35c 06d494
edge 06d35c 06d49c
edge 06d35c 06d4a4
edge 06d630 06d720
edge 06d630 06d728
edge 06d630 06d730
edge 06d630 06d738
edge 06d630 06d740
edge 06d630 06d748
edge 06d630 06d750
edge 06d630 06d758
edge 06d630 06d760
edge 06d630 06d768
edge 06d630 06d770
edge 06da28 068200
edge 06da28 068770
edge 06da28 068980
edge 06da28 068b60
edge 06da28 069740
edge 06da28 069750
edge 06da28 0698d0
edge 06da28 069920
edge 06da28 06a110
edge 06da28 06a310
edge 06da28 06a8b0
edge 06da28 06a8c0
edge 06da4c 068200
edge 06da4c 0682e0
edge 06da4c 068770
edge 06da4c 068980
edge 06da4c 069740
edge 06da4c 069750
edge 06da4c 0698d0
edge 06da4c 069920
edge 06da4c 06a110
edge 06da4c 06a310
edge 06da4c 06a8b0
edge 06da4c 06a8c0
edge 06da4c 06a8d0
edge 0725b0 072650
edge 0725b0 072664
edge 0725b0 072688
edge 0725b0 07269c
edge 0725b0 0726ec
edge 0725b0 07272c
edge 072f7c 07301c
edge 072f7c 073030
edge 072f7c 0732cc
edge 072f7c 073408
edge 072f7c 0734d4
edge 072f7c 0743d8
edge 0753e4 075414
edge 0753e4 07541c
edge 0753e4 075424
edge 0753e4 07542c
edge 078884 0788a4
edge 078884 0788ac
edge 078884 0788b8
edge 078884 0788c4
edge 078884 0788d0
edge 078884 0788dc
edge 078884 0788e8
edge 0803c4 037f80
edge 0803c4 038a50
edge 0803e8 037f80
edge 0803e8 038a50
edge 0810bc 037f80
edge 0810bc 038a50
edge 089bb0 089bd0
edge 089bb0 089c04
edge 089bb0 089c3c
edge 089bb0 089c7c
edge 08f24c 083a00
edge 08f278 081420
edge 08f278 0828a0
edge 08f278 082b40
edge 08f278 082bb0
edge 08f278 082c90
edge 08f278 083040
edge 08f278 0830b0
edge 08f278 083260
edge 08f278 0835f0
edge 08f278 086f20
edge 08f278 089a00
edge 08f278 089aa0
edge 08f278 089c80
edge 08f278 08d920
edge 099c9c 098d10
edge 099d44 099440
edge 099d98 099a70
edge 099da8 099e80
edge 099df8 099c10
edge 099e20 099d00
edge 099e20 099f50
edge 09a240 09a9d0
edge 09a240 09ab80
edge 09d44c 09d490
edge 09d44c 09d4bc
edge 09d44c 09d4d0
edge 09d44c 09d4e0
edge 09d44c 09d4f4
edge 09d44c 09d504
edge 09d44c 09d514
edge 09d44c 09d544
edge 09d44c 09d574
edge 09d44c 09d598
edge 09d44c 09d5bc
edge 09d44c 09d5e0
edge 09d44c 09d604
edge 09d44c 09d628
edge 09d44c 09d654
edge 0a0dd0 0a0dec
edge 0a0dd0 0a0e58
edge 0a0dd0 0a0f68
edge 0a0dd0 0a0fec
edge 0a0dd0 0a1030
edge 0a0dd0 0a10d0
edge 0a540c 0a544c
edge 0a540c 0a54b0
edge 0a540c 0a54bc
edge 0a540c 0a54e0
edge 0a540c 0a54e8
edge 0a540c 0a54f0
edge 0a540c 0a551c
edge 0a540c 0a5548
edge 0a540c 0a5574
edge 0a540c 0a55a0
edge 0a540c 0a55cc
edge 0a540c 0a55f8
edge 0a540c 0a5624
edge 0a540c 0a5650
edge 0a7974 0a799c
edge 0a7974 0a7ac0
edge 0a7974 0a7b64
edge 0a7974 0a7bac
edge 0a7974 0a7c28
edge 0a7974 0a7c84
edge 0a7974 0a7da4
edge 0a7974 0a7dec
edge 0a7974 0a7eb0
edge 0aa428 0aa4fc
edge 0aa428 0aa508
edge 0aa428 0aa514
edge 0aa428 0aa520
edge 0aa428 0aa52c
edge 0aa428 0aa538
edge 0aa428 0aa544
edge 0aa428 0aa550
edge 0aa428 0aa55c
edge 0aa428 0aa568
edge 0aa428 0aa574
edge 0aa428 0aa580
edge 0aa428 0aa58c
edge 0aa428 0aa598
edge 0aa428 0aa5a4
edge 0aa428 0aa5b0
edge 0aa428 0aa5bc
edge 0aa428 0aa5c8
edge 0aa428 0aa5d4
edge 0aa428 0aa5e0
edge 0aa428 0aa5ec
edge 0aa428 0aa5f8
edge 0aa428 0aa604
edge 0aa428 0aa610
edge 0aa428 0aa61c
edge 0aa428 0aa628
edge 0aa428 0aa634
edge 0aa428 0aa640
edge 0aa428 0aa64c
edge 0aa428 0aa658
edge 0aa428 0aa664
edge 0aa428 0aa670
edge 0aa428 0aa67c
edge 0aa428 0aa688
edge 0aa428 0aa694
edge 0aa428 0aa6a0
edge 0aa428 0aa6ac
edge 0aa428 0aa6b8
edge 0aa428 0aa6c4
edge 0aa428 0aa6d0
edge 0aa428 0aa6dc
edge 0aa860 0aa934
edge 0aa860 0aa940
edge 0aa860 0aa94c
edge 0aa860 0aa958
edge 0aa860 0aa964
edge 0aa860 0aa970
edge 0aa860 0aa97c
edge 0aa860 0aa988
edge 0aa860 0aa994
edge 0aa860 0aa9a0
edge 0aa860 0aa9ac
edge 0aa860 0aa9b8
edge 0aa860 0aa9c4
edge 0aa860 0aa9d0
edge 0aa860 0aa9dc
edge 0aa860 0aa9e8
edge 0aa860 0aa9f4
edge 0aa860 0aaa00
edge 0aa860 0aaa0c
edge 0aa860 0aaa18
edge 0aa860 0aaa24
edge 0aa860 0aaa30
edge 0aa860 0aaa3c
edge 0aa860 0aaa48
edge 0aa860 0aaa54
edge 0aa860 0aaa60
edge 0aa860 0aaa6c
edge 0aa860 0aaa78
edge 0aa860 0aaa84
edge 0aa860 0aaa90
edge 0aa860 0aaa9c
edge 0aa860 0aaaa8
edge 0aa860 0aaab4
edge 0aa860 0aaac0
edge 0aa860 0aaacc
edge 0aa860 0aaad8
edge 0aa860 0aaae4
edge 0aa860 0aaaf0
edge 0aa860 0aaafc
edge 0adee4 0adf18
edge 0adee4 0adf24
edge 0adee4 0adf80
edge 0adee4 0adf8c
edge 0adee4 0adfc8
edge 0adee4 0adfe8
edge 0adee4 0ae044
edge 0adee4 0ae064
edge 0adee4 0ae0c4
edge 0aec1c 0aec50
edge 0aec1c 0aec60
edge 0aec1c 0aec94
edge 0aec1c 0aecd0
edge 0aec1c 0aecf8
edge 0aec1c 0aed3c
edge 0aec1c 0aed70
edge 0aec1c 0aedac
edge 0aec1c 0aedd4
edge 0aec1c 0aee14
edge 0b18dc 0b1934
edge 0b18dc 0b195c
edge 0b18dc 0b1984
edge 0b18dc 0b19ac
edge 0b18dc 0b19d4
edge 0b18dc 0b19fc
edge 0b18dc 0b1a24
edge 0b18dc 0b1a4c
edge 0b18dc 0b1a74
edge 0b18dc 0b1a9c
edge 0c735c 0c730c
)MAP";
