// TCA-GBM Ablation Model M1 for ESP32-S3 (COMSNETS 2027)
// Hardware: Xtensa 32-bit LX7 single-precision hardware FPU
// Classes: 8 | Features: 62

#include <math.h>
#include <string.h>
#include <string.h>
static void softmax(float *x, int size, float *result) {
    float max = x[0];
    for (int i = 1; i < size; ++i) {
        if (x[i] > max)
            max = x[i];
    }
    float sum = 0.0;
    for (int i = 0; i < size; ++i) {
        result[i] = exp(x[i] - max);
        sum += result[i];
    }
    for (int i = 0; i < size; ++i)
        result[i] /= sum;
}
#ifdef __cplusplus
extern "C" {
#endif

void score(float * input, float * output) {
    float var0[8];
    float var1;
    if (input[42] < 0.6010457) {
        if (input[10] < 0.81855595) {
            if (input[54] < -1.0090669) {
                if (input[10] < 0.41866958) {
                    var1 = -0.04047324;
                } else {
                    var1 = 0.058207296;
                }
            } else {
                if (input[49] < 2.09839) {
                    var1 = -0.045402307;
                } else {
                    var1 = -0.016163504;
                }
            }
        } else {
            if (input[11] < -0.444791) {
                var1 = 0.21315555;
            } else {
                var1 = -0.034849633;
            }
        }
    } else {
        if (input[10] < 0.2889463) {
            var1 = 0.0146649;
        } else {
            var1 = 0.30344257;
        }
    }
    float var2;
    if (input[42] < 0.6010457) {
        if (input[29] < 0.7464726) {
            if (input[42] < 0.44639757) {
                if (input[50] < -1.1319168) {
                    var2 = -0.021397872;
                } else {
                    var2 = -0.04510277;
                }
            } else {
                var2 = 0.045278467;
            }
        } else {
            if (input[43] < 0.015655696) {
                var2 = 0.20622733;
            } else {
                var2 = -0.03640247;
            }
        }
    } else {
        if (input[29] < -0.13896416) {
            var2 = -0.014817296;
        } else {
            var2 = 0.22837688;
        }
    }
    float var3;
    if (input[42] < 0.44639757) {
        if (input[10] < 0.81855595) {
            if (input[0] < 1.5995893) {
                if (input[49] < 2.09839) {
                    var3 = -0.04481079;
                } else {
                    var3 = -0.016062744;
                }
            } else {
                var3 = -0.006015784;
            }
        } else {
            if (input[61] < 0.8440708) {
                var3 = 0.16698852;
            } else {
                var3 = 0.0016463597;
            }
        }
    } else {
        if (input[10] < -0.3292914) {
            var3 = -0.03841077;
        } else {
            if (input[28] < -0.26385704) {
                var3 = 0.09331204;
            } else {
                var3 = 0.1902238;
            }
        }
    }
    float var4;
    if (input[42] < 0.44639757) {
        if (input[10] < 0.81855595) {
            if (input[52] < -1.1457458) {
                var4 = -0.000731496;
            } else {
                if (input[43] < -0.2946409) {
                    var4 = -0.014278199;
                } else {
                    var4 = -0.04451963;
                }
            }
        } else {
            if (input[13] < -0.87083995) {
                var4 = 0.14175712;
            } else {
                var4 = -0.03444175;
            }
        }
    } else {
        if (input[10] < -0.3292914) {
            var4 = -0.0374551;
        } else {
            if (input[47] < 0.23587768) {
                var4 = 0.15933628;
            } else {
                var4 = 0.0724646;
            }
        }
    }
    float var5;
    if (input[42] < 0.44639757) {
        if (input[10] < 0.81855595) {
            if (input[13] < -1.2265806) {
                if (input[51] < -1.1010048) {
                    var5 = -0.03398937;
                } else {
                    var5 = 0.024649445;
                }
            } else {
                var5 = -0.044239983;
            }
        } else {
            if (input[20] < 0.75131524) {
                var5 = 0.12768015;
            } else {
                var5 = -0.015389635;
            }
        }
    } else {
        if (input[29] < -0.13896416) {
            var5 = -0.037112787;
        } else {
            var5 = 0.1369027;
        }
    }
    float var6;
    if (input[42] < 0.44639757) {
        if (input[29] < 0.7464726) {
            if (input[37] < 1.9111114) {
                var6 = -0.043989606;
            } else {
                var6 = -0.012490984;
            }
        } else {
            if (input[32] < -0.38817915) {
                var6 = 0.1271056;
            } else {
                var6 = -0.03526014;
            }
        }
    } else {
        if (input[10] < -0.3292914) {
            var6 = -0.035074472;
        } else {
            if (input[13] < 0.7998479) {
                var6 = 0.12356186;
            } else {
                var6 = 0.054619577;
            }
        }
    }
    float var7;
    if (input[42] < 0.44639757) {
        if (input[29] < 0.7464726) {
            if (input[1] < -1.6387613) {
                var7 = 0.006074397;
            } else {
                var7 = -0.043740228;
            }
        } else {
            if (input[13] < -0.87083995) {
                var7 = 0.10922064;
            } else {
                var7 = -0.033811398;
            }
        }
    } else {
        if (input[29] < -0.45611802) {
            var7 = -0.034967788;
        } else {
            if (input[6] < -0.45819598) {
                var7 = 0.11015233;
            } else {
                var7 = 0.040060077;
            }
        }
    }
    float var8;
    if (input[42] < 0.38296908) {
        if (input[10] < 0.69778675) {
            var8 = -0.04346851;
        } else {
            if (input[13] < -0.87083995) {
                var8 = 0.11484852;
            } else {
                var8 = -0.03630915;
            }
        }
    } else {
        if (input[29] < -0.13896416) {
            var8 = -0.03585654;
        } else {
            if (input[6] < -0.45819598) {
                var8 = 0.100696035;
            } else {
                var8 = 0.029177884;
            }
        }
    }
    float var9;
    if (input[43] < -0.213141) {
        if (input[29] < -0.61774343) {
            var9 = -0.035591602;
        } else {
            if (input[28] < -0.66713727) {
                var9 = 0.03840593;
            } else {
                var9 = 0.09189476;
            }
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[55] < 2.2751188) {
                var9 = -0.043274462;
            } else {
                var9 = -0.015771797;
            }
        } else {
            if (input[12] < -0.2711605) {
                var9 = 0.08748396;
            } else {
                var9 = -0.016719118;
            }
        }
    }
    float var10;
    if (input[43] < -0.213141) {
        if (input[44] < -0.5152257) {
            var10 = -0.03554768;
        } else {
            if (input[43] < -0.2946409) {
                var10 = 0.08593574;
            } else {
                var10 = 0.030536417;
            }
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[12] < -1.5052557) {
                var10 = 0.018843884;
            } else {
                var10 = -0.04301525;
            }
        } else {
            if (input[56] < 0.471389) {
                var10 = -0.018653994;
            } else {
                var10 = 0.0833907;
            }
        }
    }
    float var11;
    if (input[43] < -0.213141) {
        if (input[10] < -0.6105096) {
            var11 = -0.033937242;
        } else {
            if (input[26] < -0.7261869) {
                var11 = 0.030288897;
            } else {
                var11 = 0.08117001;
            }
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[54] < -1.1540555) {
                var11 = 0.015074822;
            } else {
                var11 = -0.042818125;
            }
        } else {
            if (input[28] < 1.5677183) {
                var11 = -0.018779067;
            } else {
                var11 = 0.07669301;
            }
        }
    }
    float var12;
    if (input[43] < -0.213141) {
        if (input[10] < -0.6105096) {
            var12 = -0.033382524;
        } else {
            if (input[6] < -0.07382222) {
                var12 = 0.07597791;
            } else {
                var12 = 0.0130859865;
            }
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[28] < 0.51584375) {
                var12 = -0.034486167;
            } else {
                var12 = 0.07572419;
            }
        } else {
            if (input[42] < 0.6842998) {
                var12 = -0.042607754;
            } else {
                var12 = 0.025546197;
            }
        }
    }
    float var13;
    if (input[43] < -0.213141) {
        if (input[10] < -0.6105096) {
            var13 = -0.03288177;
        } else {
            if (input[6] < -0.09423356) {
                var13 = 0.0721519;
            } else {
                var13 = 0.012857531;
            }
        }
    } else {
        if (input[13] < -1.2395345) {
            if (input[28] < 0.90671676) {
                var13 = -0.016848119;
            } else {
                var13 = 0.07585813;
            }
        } else {
            if (input[42] < 0.6842998) {
                var13 = -0.042427156;
            } else {
                var13 = 0.029413141;
            }
        }
    }
    float var14;
    if (input[43] < -0.213141) {
        if (input[10] < 0.40579617) {
            if (input[30] < 0.80504453) {
                var14 = -0.035317257;
            } else {
                var14 = 0.01392835;
            }
        } else {
            var14 = 0.06778406;
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[42] < -0.05370465) {
                var14 = -0.03547843;
            } else {
                var14 = 0.06317816;
            }
        } else {
            if (input[31] < -1.3312259) {
                var14 = 0.011408667;
            } else {
                var14 = -0.04221312;
            }
        }
    }
    float var15;
    if (input[43] < -0.213141) {
        if (input[10] < -0.39188728) {
            var15 = -0.033225577;
        } else {
            if (input[10] < 0.40579617) {
                var15 = 0.021879844;
            } else {
                var15 = 0.06564324;
            }
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[43] < 0.066975154) {
                var15 = 0.07527818;
            } else {
                var15 = -0.012510385;
            }
        } else {
            if (input[42] < 0.6842998) {
                var15 = -0.042041197;
            } else {
                var15 = 0.027430382;
            }
        }
    }
    float var16;
    if (input[42] < 0.38296908) {
        if (input[10] < 0.69778675) {
            if (input[0] < 1.5686846) {
                var16 = -0.041845344;
            } else {
                var16 = -0.014152144;
            }
        } else {
            if (input[12] < -0.82877916) {
                var16 = 0.07650235;
            } else {
                var16 = -0.031970203;
            }
        }
    } else {
        if (input[10] < -0.3292914) {
            var16 = -0.034567486;
        } else {
            if (input[6] < -0.47579193) {
                var16 = 0.06315242;
            } else {
                var16 = 0.020511078;
            }
        }
    }
    float var17;
    if (input[43] < -0.213141) {
        if (input[10] < 0.45932224) {
            var17 = -0.008707257;
        } else {
            var17 = 0.06058846;
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[54] < -1.1540555) {
                var17 = 0.020239662;
            } else {
                var17 = -0.041658893;
            }
        } else {
            if (input[28] < 1.5945609) {
                var17 = -0.007449555;
            } else {
                var17 = 0.05659914;
            }
        }
    }
    float var18;
    if (input[42] < 0.38296908) {
        if (input[29] < 0.90185106) {
            if (input[9] < -1.3359231) {
                var18 = 0.0051736147;
            } else {
                var18 = -0.04153559;
            }
        } else {
            if (input[5] < 1.0041963) {
                var18 = 0.011497949;
            } else {
                var18 = 0.05035452;
            }
        }
    } else {
        if (input[13] < 1.1189226) {
            var18 = 0.05744694;
        } else {
            var18 = -0.024947524;
        }
    }
    float var19;
    if (input[43] < -0.213141) {
        if (input[13] < 0.7998479) {
            if (input[52] < 0.9422147) {
                var19 = 0.058248185;
            } else {
                var19 = 0.018715182;
            }
        } else {
            var19 = -0.015537017;
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[42] < -0.05370465) {
                var19 = -0.032990392;
            } else {
                var19 = 0.060870025;
            }
        } else {
            if (input[42] < 0.38296908) {
                var19 = -0.041259926;
            } else {
                var19 = -0.0063309446;
            }
        }
    }
    float var20;
    if (input[42] < 0.38296908) {
        if (input[29] < 0.7464726) {
            if (input[37] < 1.8479958) {
                var20 = -0.0412106;
            } else {
                var20 = 0.021084111;
            }
        } else {
            if (input[5] < 0.9136062) {
                var20 = -0.0034813571;
            } else {
                var20 = 0.05481943;
            }
        }
    } else {
        if (input[13] < 1.1189226) {
            if (input[0] < 0.88371766) {
                var20 = 0.05526195;
            } else {
                var20 = 0.024182307;
            }
        } else {
            var20 = -0.025703942;
        }
    }
    float var21;
    if (input[43] < -0.1142247) {
        if (input[29] < 0.43220395) {
            if (input[4] < -0.54638624) {
                var21 = -0.03521278;
            } else {
                var21 = 0.012145979;
            }
        } else {
            var21 = 0.05440394;
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[31] < -0.80012774) {
                var21 = -0.014219074;
            } else {
                var21 = -0.041067965;
            }
        } else {
            var21 = 0.025079278;
        }
    }
    float var22;
    if (input[29] < 0.5022786) {
        if (input[42] < 0.44639757) {
            if (input[50] < -1.0888041) {
                var22 = -0.012205458;
            } else {
                var22 = -0.040906206;
            }
        } else {
            if (input[28] < 1.5945609) {
                var22 = -0.026957028;
            } else {
                var22 = 0.0446496;
            }
        }
    } else {
        if (input[42] < -0.05370465) {
            var22 = -0.035291396;
        } else {
            if (input[7] < -0.36920568) {
                var22 = 0.009164035;
            } else {
                var22 = 0.055007067;
            }
        }
    }
    float var23;
    if (input[43] < -0.213141) {
        if (input[29] < 0.41812193) {
            var23 = 0.007357204;
        } else {
            var23 = 0.050662946;
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[43] < 0.066975154) {
                var23 = 0.058769207;
            } else {
                var23 = -0.012098693;
            }
        } else {
            if (input[31] < -1.2079984) {
                var23 = 0.009035669;
            } else {
                var23 = -0.04074625;
            }
        }
    }
    float var24;
    if (input[43] < -0.274332) {
        if (input[16] < 0.9691059) {
            if (input[13] < 0.49447414) {
                var24 = 0.05127026;
            } else {
                var24 = 0.021861203;
            }
        } else {
            var24 = -0.0047155917;
        }
    } else {
        if (input[42] < 0.44639757) {
            if (input[54] < -1.1540555) {
                var24 = 0.01631751;
            } else {
                var24 = -0.040648244;
            }
        } else {
            var24 = 0.024935795;
        }
    }
    float var25;
    if (input[29] < 0.50768733) {
        if (input[42] < 0.22472927) {
            var25 = -0.04041309;
        } else {
            if (input[13] < 0.54271656) {
                var25 = 0.034460407;
            } else {
                var25 = -0.03589641;
            }
        }
    } else {
        if (input[42] < -0.05370465) {
            var25 = -0.03387567;
        } else {
            if (input[50] < 0.21576764) {
                var25 = 0.051806334;
            } else {
                var25 = 0.01492476;
            }
        }
    }
    float var26;
    if (input[29] < 0.5022786) {
        if (input[42] < 0.44639757) {
            var26 = -0.040386744;
        } else {
            if (input[13] < 0.54271656) {
                var26 = 0.041120015;
            } else {
                var26 = -0.03456157;
            }
        }
    } else {
        if (input[42] < -0.06076532) {
            var26 = -0.034077194;
        } else {
            if (input[50] < 0.28111652) {
                var26 = 0.049764242;
            } else {
                var26 = 0.0181835;
            }
        }
    }
    float var27;
    if (input[43] < -0.213141) {
        if (input[10] < 0.40579617) {
            var27 = -0.0024191022;
        } else {
            var27 = 0.046956185;
        }
    } else {
        if (input[28] < 1.1831255) {
            var27 = -0.038681876;
        } else {
            if (input[16] < -0.6358088) {
                var27 = 0.043129344;
            } else {
                if (input[23] < -0.12313051) {
                    var27 = -0.032584168;
                } else {
                    var27 = -0.0035377638;
                }
            }
        }
    }
    float var28;
    if (input[29] < 0.5022786) {
        if (input[42] < 0.22472927) {
            var28 = -0.039973754;
        } else {
            if (input[13] < -0.008251762) {
                var28 = 0.039556425;
            } else {
                var28 = -0.026977794;
            }
        }
    } else {
        if (input[42] < -0.05370465) {
            var28 = -0.031827662;
        } else {
            if (input[60] < 1.7029824) {
                var28 = 0.048658323;
            } else {
                var28 = 0.020019012;
            }
        }
    }
    float var29;
    if (input[29] < 0.5022786) {
        if (input[42] < 0.46698377) {
            var29 = -0.0399856;
        } else {
            var29 = 0.012453812;
        }
    } else {
        if (input[42] < -0.05370465) {
            var29 = -0.031961717;
        } else {
            if (input[50] < 0.21576764) {
                var29 = 0.049074534;
            } else {
                var29 = 0.020465886;
            }
        }
    }
    float var30;
    if (input[43] < -0.213141) {
        if (input[33] < 0.92643917) {
            var30 = 0.045227207;
        } else {
            var30 = -0.0018270612;
        }
    } else {
        if (input[13] < -1.1897614) {
            if (input[43] < 0.066975154) {
                var30 = 0.05040893;
            } else {
                var30 = -0.011368564;
            }
        } else {
            if (input[31] < -1.054473) {
                var30 = 0.0;
            } else {
                var30 = -0.03991514;
            }
        }
    }
    float var31;
    if (input[29] < 0.5022786) {
        if (input[43] < -0.6430972) {
            var31 = 0.021403708;
        } else {
            if (input[42] < 0.46698377) {
                var31 = -0.03968619;
            } else {
                var31 = -0.00042991145;
            }
        }
    } else {
        if (input[42] < -0.05370465) {
            var31 = -0.032051705;
        } else {
            if (input[50] < 0.1391226) {
                var31 = 0.047296256;
            } else {
                var31 = 0.021388361;
            }
        }
    }
    float var32;
    if (input[43] < -0.213141) {
        if (input[13] < 0.49447414) {
            if (input[52] < 0.65508497) {
                var32 = 0.046423387;
            } else {
                var32 = 0.01938558;
            }
        } else {
            var32 = -0.005028748;
        }
    } else {
        if (input[13] < -1.1897614) {
            var32 = 0.0104709845;
        } else {
            if (input[31] < -0.88188785) {
                var32 = -0.008700618;
            } else {
                var32 = -0.039555147;
            }
        }
    }
    float var33;
    if (input[31] < 0.74574697) {
        if (input[35] < -0.92275107) {
            var33 = 0.039521165;
        } else {
            if (input[31] < 0.50563544) {
                var33 = -0.045422427;
            } else {
                var33 = -0.0019496687;
            }
        }
    } else {
        var33 = 0.2944319;
    }
    float var34;
    if (input[31] < 0.7761623) {
        if (input[35] < -0.92275107) {
            var34 = 0.033749152;
        } else {
            if (input[31] < 0.49482808) {
                var34 = -0.04510759;
            } else {
                var34 = 0.00950978;
            }
        }
    } else {
        if (input[31] < 1.0438699) {
            var34 = 0.113133855;
        } else {
            var34 = 0.23020837;
        }
    }
    float var35;
    if (input[31] < 0.74574697) {
        if (input[58] < -1.9554925) {
            var35 = 0.009052825;
        } else {
            if (input[56] < 0.5183908) {
                var35 = -0.044829015;
            } else {
                var35 = -0.014353519;
            }
        }
    } else {
        if (input[56] < 0.127682) {
            var35 = 0.07935138;
        } else {
            var35 = 0.18692783;
        }
    }
    float var36;
    if (input[31] < 0.6529837) {
        if (input[13] < -1.2954701) {
            var36 = -0.0016839323;
        } else {
            if (input[56] < 0.5183003) {
                var36 = -0.04453584;
            } else {
                var36 = -0.013924543;
            }
        }
    } else {
        if (input[23] < 0.6755288) {
            var36 = 0.15956609;
        } else {
            var36 = 0.07683411;
        }
    }
    float var37;
    if (input[31] < 0.6529837) {
        if (input[58] < -2.1703737) {
            var37 = 0.0047661206;
        } else {
            if (input[40] < -0.23941754) {
                var37 = -0.013730713;
            } else {
                var37 = -0.044256028;
            }
        }
    } else {
        if (input[24] < -0.28243846) {
            var37 = 0.03269169;
        } else {
            var37 = 0.1356266;
        }
    }
    float var38;
    if (input[31] < 0.6529837) {
        if (input[61] < -0.8169397) {
            if (input[11] < -0.5059571) {
                var38 = 0.04525182;
            } else {
                var38 = -0.03391305;
            }
        } else {
            var38 = -0.043983348;
        }
    } else {
        if (input[27] < 0.26905486) {
            var38 = 0.12171712;
        } else {
            var38 = 0.034622706;
        }
    }
    float var39;
    if (input[31] < 0.6529837) {
        if (input[13] < -1.2954701) {
            var39 = 0.015874708;
        } else {
            if (input[31] < 0.50563544) {
                var39 = -0.043731436;
            } else {
                var39 = 0.005832692;
            }
        }
    } else {
        if (input[27] < 0.28591663) {
            var39 = 0.10915529;
        } else {
            var39 = -0.0017673498;
        }
    }
    float var40;
    if (input[31] < 0.6529837) {
        if (input[58] < -2.1703737) {
            var40 = 0.036091276;
        } else {
            if (input[43] < 0.66246617) {
                var40 = -0.04348377;
            } else {
                var40 = -0.0133453505;
            }
        }
    } else {
        if (input[1] < -0.2779836) {
            var40 = 0.027803404;
        } else {
            var40 = 0.10027441;
        }
    }
    float var41;
    if (input[31] < 0.6529837) {
        if (input[35] < -0.92275107) {
            var41 = 0.021455381;
        } else {
            if (input[31] < 0.49482808) {
                var41 = -0.04326899;
            } else {
                var41 = 0.0012210887;
            }
        }
    } else {
        if (input[23] < 0.76067674) {
            var41 = 0.09240345;
        } else {
            var41 = 0.01421916;
        }
    }
    float var42;
    if (input[6] < 0.7737479) {
        if (input[35] < -0.92275107) {
            var42 = 0.057184227;
        } else {
            if (input[6] < 0.5153152) {
                var42 = -0.043038014;
            } else {
                var42 = -0.002052738;
            }
        }
    } else {
        if (input[24] < -0.33915868) {
            var42 = 0.010908827;
        } else {
            var42 = 0.08581882;
        }
    }
    float var43;
    if (input[43] < 0.3084636) {
        if (input[28] < 1.7581865) {
            if (input[43] < 0.19836721) {
                if (input[28] < 1.6737586) {
                    var43 = -0.041392386;
                } else {
                    var43 = -0.0038380693;
                }
            } else {
                if (input[28] < -0.35994732) {
                    var43 = -0.03477838;
                } else {
                    var43 = 0.030658612;
                }
            }
        } else {
            if (input[43] < 0.040170077) {
                var43 = -0.006701163;
            } else {
                var43 = 0.07141363;
            }
        }
    } else {
        if (input[20] < -0.5547873) {
            var43 = -0.03805294;
        } else {
            if (input[19] < -0.41539124) {
                var43 = 0.028177628;
            } else {
                if (input[52] < 0.47834724) {
                    var43 = 0.084709436;
                } else {
                    var43 = 0.040413134;
                }
            }
        }
    }
    float var44;
    if (input[31] < 0.6529837) {
        if (input[58] < -2.1703737) {
            var44 = 0.011342441;
        } else {
            if (input[31] < 0.49482808) {
                var44 = -0.042595647;
            } else {
                var44 = -0.0015131918;
            }
        }
    } else {
        if (input[29] < 0.5682858) {
            var44 = 0.076139726;
        } else {
            var44 = 0.009993543;
        }
    }
    float var45;
    if (input[6] < 0.7737479) {
        if (input[43] < 0.359438) {
            var45 = -0.0418264;
        } else {
            if (input[12] < -0.9421509) {
                var45 = 0.092772275;
            } else {
                var45 = -0.038113914;
            }
        }
    } else {
        if (input[24] < -0.28243846) {
            var45 = 0.010852746;
        } else {
            var45 = 0.07186291;
        }
    }
    float var46;
    if (input[31] < 0.49482808) {
        if (input[54] < -1.1464674) {
            var46 = 0.016456531;
        } else {
            var46 = -0.042239275;
        }
    } else {
        if (input[1] < -0.48669812) {
            var46 = -0.020602234;
        } else {
            if (input[56] < 0.127682) {
                var46 = 0.021619849;
            } else {
                var46 = 0.07029059;
            }
        }
    }
    float var47;
    if (input[6] < 0.5057545) {
        if (input[13] < -1.3924438) {
            var47 = 0.021574987;
        } else {
            var47 = -0.042035297;
        }
    } else {
        if (input[24] < -0.51379937) {
            var47 = -0.036315396;
        } else {
            if (input[13] < 0.49447414) {
                var47 = 0.06664666;
            } else {
                var47 = 0.02758097;
            }
        }
    }
    float var48;
    if (input[31] < 0.49482808) {
        if (input[16] < -0.9786003) {
            var48 = -0.012660325;
        } else {
            var48 = -0.041908994;
        }
    } else {
        if (input[24] < -0.35720932) {
            var48 = -0.03704901;
        } else {
            if (input[17] < 0.43129605) {
                var48 = 0.064909905;
            } else {
                var48 = 0.02768309;
            }
        }
    }
    float var49;
    if (input[31] < 0.49482808) {
        if (input[54] < -1.1464674) {
            var49 = 0.01962767;
        } else {
            var49 = -0.041696414;
        }
    } else {
        if (input[24] < -0.51379937) {
            var49 = -0.035549823;
        } else {
            if (input[17] < 0.5771012) {
                var49 = 0.06334072;
            } else {
                var49 = 0.016434826;
            }
        }
    }
    float var50;
    if (input[31] < 0.50563544) {
        if (input[37] < 1.9111114) {
            var50 = -0.04153583;
        } else {
            var50 = 0.0044158343;
        }
    } else {
        if (input[24] < -0.51379937) {
            var50 = -0.034825698;
        } else {
            if (input[30] < -0.5167078) {
                var50 = 0.023938207;
            } else {
                var50 = 0.06043668;
            }
        }
    }
    float var51;
    if (input[31] < 0.49482808) {
        if (input[22] < -2.3888297) {
            var51 = 0.02306905;
        } else {
            var51 = -0.041368164;
        }
    } else {
        if (input[27] < 0.4973265) {
            var51 = 0.057030585;
        } else {
            var51 = -0.024063762;
        }
    }
    float var52;
    if (input[31] < 0.49482808) {
        if (input[54] < -1.1464674) {
            var52 = 0.019898158;
        } else {
            var52 = -0.04122497;
        }
    } else {
        if (input[27] < 0.4973265) {
            if (input[19] < -0.46793687) {
                var52 = 0.02370189;
            } else {
                var52 = 0.05709858;
            }
        } else {
            var52 = -0.024680883;
        }
    }
    float var53;
    if (input[42] < -0.2685681) {
        if (input[23] < 0.85006243) {
            if (input[13] < 0.69862705) {
                var53 = 0.054976314;
            } else {
                var53 = 0.0061957757;
            }
        } else {
            var53 = -0.035768524;
        }
    } else {
        if (input[35] < -0.92275107) {
            var53 = 0.044074442;
        } else {
            var53 = -0.041197803;
        }
    }
    float var54;
    if (input[31] < 0.49482808) {
        if (input[37] < 1.9111114) {
            var54 = -0.04092814;
        } else {
            var54 = 0.005444225;
        }
    } else {
        if (input[24] < -0.51379937) {
            var54 = -0.034211922;
        } else {
            if (input[17] < 0.4402914) {
                var54 = 0.05410619;
            } else {
                var54 = 0.01648344;
            }
        }
    }
    float var55;
    if (input[31] < 0.6529837) {
        if (input[13] < -1.2954701) {
            var55 = 0.015324321;
        } else {
            if (input[56] < 0.5163129) {
                var55 = -0.040843222;
            } else {
                var55 = -0.013335473;
            }
        }
    } else {
        if (input[27] < 0.28591663) {
            var55 = 0.051134046;
        } else {
            var55 = 0.009781865;
        }
    }
    float var56;
    if (input[31] < 0.74574697) {
        if (input[13] < -1.2954701) {
            var56 = 0.029903712;
        } else {
            if (input[18] < -1.395857) {
                var56 = -0.014040024;
            } else {
                var56 = -0.04078161;
            }
        }
    } else {
        if (input[24] < -0.2679699) {
            var56 = 0.009949932;
        } else {
            var56 = 0.050296113;
        }
    }
    float var57;
    if (input[31] < 0.6529837) {
        if (input[58] < -1.192011) {
            var57 = -0.0041507864;
        } else {
            var57 = -0.04057332;
        }
    } else {
        if (input[27] < 0.26905486) {
            var57 = 0.048816703;
        } else {
            var57 = -0.004763173;
        }
    }
    float var58;
    if (input[31] < 0.49482808) {
        if (input[24] < -1.3874635) {
            var58 = 0.006007093;
        } else {
            var58 = -0.040393353;
        }
    } else {
        if (input[24] < -0.35720932) {
            var58 = -0.023287034;
        } else {
            var58 = 0.04719605;
        }
    }
    float var59;
    if (input[6] < 0.45152014) {
        if (input[22] < -2.179101) {
            var59 = 0.0066071814;
        } else {
            var59 = -0.040241707;
        }
    } else {
        if (input[9] < -0.7036253) {
            var59 = -0.0121876355;
        } else {
            if (input[8] < -0.53494704) {
                var59 = 0.008237277;
            } else {
                var59 = 0.048553217;
            }
        }
    }
    float var60;
    if (input[31] < 0.6529837) {
        if (input[58] < -2.1703737) {
            var60 = 0.03265024;
        } else {
            if (input[36] < -1.1630865) {
                var60 = -0.0143634565;
            } else {
                var60 = -0.040152412;
            }
        }
    } else {
        if (input[31] < 0.93715686) {
            var60 = 0.014838194;
        } else {
            var60 = 0.04705504;
        }
    }
    float var61;
    if (input[31] < 0.49482808) {
        if (input[26] < 2.2431726) {
            var61 = -0.03992673;
        } else {
            var61 = 0.00637961;
        }
    } else {
        if (input[24] < -0.35720932) {
            var61 = -0.015264337;
        } else {
            var61 = 0.045411248;
        }
    }
    float var62;
    if (input[31] < 0.49482808) {
        if (input[12] < -1.3549811) {
            var62 = 0.006264415;
        } else {
            var62 = -0.039775684;
        }
    } else {
        if (input[11] < 0.67793936) {
            if (input[22] < 0.77258766) {
                var62 = 0.047975764;
            } else {
                var62 = 0.017234027;
            }
        } else {
            var62 = -0.010476789;
        }
    }
    float var63;
    if (input[31] < 0.49482808) {
        if (input[22] < -2.311502) {
            var63 = 0.024474546;
        } else {
            var63 = -0.039757274;
        }
    } else {
        if (input[27] < 0.4973265) {
            var63 = 0.044275213;
        } else {
            var63 = -0.01451815;
        }
    }
    float var64;
    if (input[6] < 0.5057545) {
        if (input[13] < -1.2496821) {
            var64 = 0.013137534;
        } else {
            var64 = -0.038103905;
        }
    } else {
        if (input[19] < -0.46793687) {
            var64 = 0.00044377163;
        } else {
            var64 = 0.04269716;
        }
    }
    float var65;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.24947475) {
            if (input[23] < -1.1790951) {
                var65 = 0.004726154;
            } else {
                var65 = -0.043737583;
            }
        } else {
            if (input[44] < 0.12616456) {
                var65 = 0.11638676;
            } else {
                var65 = 0.29873744;
            }
        }
    } else {
        if (input[24] < 1.7646202) {
            var65 = -0.045377605;
        } else {
            var65 = 0.004726154;
        }
    }
    float var66;
    if (input[59] < 1.110475) {
        if (input[11] < -1.190564) {
            if (input[0] < -0.18189454) {
                var66 = -0.041725863;
            } else {
                var66 = 0.14555536;
            }
        } else {
            if (input[59] < 0.919364) {
                if (input[24] < 1.7784604) {
                    var66 = -0.04504886;
                } else {
                    var66 = -0.014172177;
                }
            } else {
                if (input[2] < -0.022342797) {
                    var66 = -0.034270074;
                } else {
                    var66 = 0.024157748;
                }
            }
        }
    } else {
        if (input[23] < -0.8941875) {
            if (input[21] < 1.6567745) {
                var66 = 0.22996405;
            } else {
                var66 = 0.101718836;
            }
        } else {
            var66 = -0.04224374;
        }
    }
    float var67;
    if (input[59] < 1.110475) {
        if (input[11] < -1.2290294) {
            if (input[45] < -0.031059813) {
                var67 = -0.037559442;
            } else {
                var67 = 0.13314243;
            }
        } else {
            if (input[59] < 0.919364) {
                if (input[26] < -0.8684932) {
                    var67 = -0.014508575;
                } else {
                    var67 = -0.04419656;
                }
            } else {
                if (input[46] < -0.18846747) {
                    var67 = -0.036751956;
                } else {
                    var67 = 0.06269908;
                }
            }
        }
    } else {
        if (input[23] < -0.8941875) {
            if (input[16] < -0.35862002) {
                var67 = 0.0928666;
            } else {
                var67 = 0.1891511;
            }
        } else {
            var67 = -0.041723866;
        }
    }
    float var68;
    if (input[23] < -0.9261923) {
        if (input[8] < 0.11448129) {
            if (input[4] < -1.1066934) {
                var68 = 0.02258719;
            } else {
                var68 = -0.043134023;
            }
        } else {
            if (input[0] < -0.18189454) {
                var68 = 0.06151071;
            } else {
                var68 = 0.15926704;
            }
        }
    } else {
        if (input[24] < 1.653827) {
            var68 = -0.04447778;
        } else {
            var68 = 0.0051020607;
        }
    }
    float var69;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.42562518) {
            if (input[52] < -0.64184016) {
                var69 = -0.014009086;
            } else {
                var69 = -0.0424719;
            }
        } else {
            if (input[8] < 0.08961925) {
                var69 = 0.043262184;
            } else {
                var69 = 0.13812047;
            }
        }
    } else {
        if (input[24] < 1.7179163) {
            var69 = -0.04418777;
        } else {
            var69 = 0.0047760447;
        }
    }
    float var70;
    if (input[23] < -0.9261923) {
        if (input[8] < 0.11448129) {
            if (input[49] < 0.04472545) {
                var70 = -0.04268284;
            } else {
                var70 = 0.058192678;
            }
        } else {
            if (input[59] < 0.7687485) {
                var70 = 0.054783296;
            } else {
                var70 = 0.12343997;
            }
        }
    } else {
        if (input[24] < 1.7300678) {
            var70 = -0.043939453;
        } else {
            var70 = 0.002271418;
        }
    }
    float var71;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.42562518) {
            if (input[49] < -1.8594038) {
                var71 = -0.013397711;
            } else {
                var71 = -0.042189483;
            }
        } else {
            if (input[26] < 1.0490817) {
                if (input[49] < -0.20180823) {
                    var71 = 0.0426729;
                } else {
                    var71 = 0.11304547;
                }
            } else {
                var71 = 0.020552501;
            }
        }
    } else {
        if (input[46] < 0.95646715) {
            var71 = -0.04366913;
        } else {
            var71 = 0.0023300922;
        }
    }
    float var72;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.2893634) {
            if (input[40] < -0.23866552) {
                var72 = 0.0046278005;
            } else {
                var72 = -0.041978102;
            }
        } else {
            if (input[59] < 0.2727721) {
                var72 = 0.022530321;
            } else {
                var72 = 0.099138975;
            }
        }
    } else {
        if (input[24] < 1.7179163) {
            var72 = -0.043386776;
        } else {
            var72 = 0.002583524;
        }
    }
    float var73;
    if (input[23] < -0.9261923) {
        if (input[30] < 0.18744677) {
            if (input[4] < -1.0318696) {
                var73 = 0.0037111528;
            } else {
                var73 = -0.041899495;
            }
        } else {
            if (input[52] < -0.48668435) {
                var73 = 0.031244805;
            } else {
                var73 = 0.092908606;
            }
        }
    } else {
        if (input[24] < 1.653827) {
            var73 = -0.04316919;
        } else {
            var73 = 0.005981351;
        }
    }
    float var74;
    if (input[11] < -0.99581) {
        if (input[0] < -0.42562518) {
            if (input[19] < -0.82379806) {
                var74 = -0.013312267;
            } else {
                var74 = -0.041446097;
            }
        } else {
            if (input[3] < -0.12079699) {
                if (input[49] < -0.20180823) {
                    var74 = 0.03907803;
                } else {
                    var74 = 0.08858136;
                }
            } else {
                var74 = -0.018363025;
            }
        }
    } else {
        if (input[11] < -0.6652719) {
            var74 = -0.010816158;
        } else {
            var74 = -0.042916846;
        }
    }
    float var75;
    if (input[23] < -0.8941875) {
        if (input[45] < -0.42562518) {
            if (input[49] < -1.5292764) {
                var75 = -0.013082649;
            } else {
                var75 = -0.040940817;
            }
        } else {
            if (input[20] < 0.2995501) {
                var75 = 0.01049763;
            } else {
                if (input[49] < -0.20180823) {
                    var75 = 0.037949067;
                } else {
                    var75 = 0.08253269;
                }
            }
        }
    } else {
        if (input[55] < 2.4024708) {
            var75 = -0.04271627;
        } else {
            var75 = -0.012947403;
        }
    }
    float var76;
    if (input[32] < -0.9826137) {
        if (input[0] < -0.43491647) {
            if (input[0] < -0.8353601) {
                var76 = -0.04051033;
            } else {
                var76 = -0.013381445;
            }
        } else {
            if (input[41] < 1.0350983) {
                if (input[3] < -0.70626587) {
                    var76 = 0.07831553;
                } else {
                    var76 = 0.036089174;
                }
            } else {
                var76 = 0.020842383;
            }
        }
    } else {
        if (input[3] < -0.7718291) {
            var76 = -0.015543582;
        } else {
            var76 = -0.04256891;
        }
    }
    float var77;
    if (input[11] < -0.99581) {
        if (input[0] < -0.42562518) {
            if (input[0] < -0.75401956) {
                var77 = -0.040168755;
            } else {
                var77 = -0.013122963;
            }
        } else {
            if (input[26] < 1.0860353) {
                if (input[8] < 0.0104375165) {
                    var77 = 0.016015606;
                } else {
                    var77 = 0.07390916;
                }
            } else {
                var77 = -0.0037826663;
            }
        }
    } else {
        var77 = -0.042347115;
    }
    float var78;
    if (input[23] < -0.78245485) {
        if (input[0] < -0.42562518) {
            var78 = -0.04001701;
        } else {
            if (input[10] < -0.040578544) {
                var78 = -0.034218684;
            } else {
                if (input[8] < 0.0104375165) {
                    var78 = 0.026525447;
                } else {
                    var78 = 0.071036145;
                }
            }
        }
    } else {
        var78 = -0.042046852;
    }
    float var79;
    if (input[23] < -0.78245485) {
        if (input[0] < -0.2893634) {
            if (input[38] < -1.0526729) {
                var79 = -0.013285668;
            } else {
                var79 = -0.039806902;
            }
        } else {
            if (input[26] < 1.0490817) {
                if (input[49] < -0.43105152) {
                    var79 = 0.013482107;
                } else {
                    var79 = 0.06863074;
                }
            } else {
                var79 = -0.004336184;
            }
        }
    } else {
        if (input[30] < 1.2425768) {
            var79 = -0.041883733;
        } else {
            var79 = -0.012158246;
        }
    }
    float var80;
    if (input[23] < -0.9261923) {
        if (input[0] < -0.40904632) {
            if (input[23] < -1.1637765) {
                var80 = -0.012911857;
            } else {
                var80 = -0.038846627;
            }
        } else {
            if (input[59] < 0.2727721) {
                var80 = 0.018678479;
            } else {
                var80 = 0.06349949;
            }
        }
    } else {
        if (input[24] < 1.5478532) {
            var80 = -0.041691363;
        } else {
            var80 = 0.0028643545;
        }
    }
    float var81;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.2893634) {
            var81 = -0.039576605;
        } else {
            if (input[6] < -0.021526974) {
                var81 = 0.014109837;
            } else {
                if (input[41] < 1.0350983) {
                    var81 = 0.062629536;
                } else {
                    var81 = 0.022931682;
                }
            }
        }
    } else {
        if (input[24] < 1.5478532) {
            var81 = -0.04150428;
        } else {
            var81 = 0.0043524117;
        }
    }
    float var82;
    if (input[32] < -0.7759706) {
        if (input[0] < -0.40904632) {
            if (input[49] < -1.3696353) {
                var82 = -0.012697424;
            } else {
                var82 = -0.039020028;
            }
        } else {
            if (input[34] < -0.37304553) {
                if (input[49] < 0.15982553) {
                    var82 = 0.027926045;
                } else {
                    var82 = 0.059996422;
                }
            } else {
                var82 = -0.007997896;
            }
        }
    } else {
        if (input[24] < 1.3361202) {
            var82 = -0.041299295;
        } else {
            var82 = -0.012071886;
        }
    }
    float var83;
    if (input[32] < -0.922231) {
        if (input[0] < -0.42562518) {
            var83 = -0.03907079;
        } else {
            if (input[49] < 0.170385) {
                var83 = 0.0055919513;
            } else {
                var83 = 0.057525713;
            }
        }
    } else {
        if (input[36] < -1.1688966) {
            var83 = -0.012150739;
        } else {
            var83 = -0.041240837;
        }
    }
    float var84;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.40904632) {
            if (input[19] < -0.67946) {
                var84 = -0.012227762;
            } else {
                var84 = -0.037558034;
            }
        } else {
            if (input[31] < -0.083777346) {
                var84 = 0.0061087464;
            } else {
                if (input[4] < 0.6064759) {
                    var84 = 0.057398748;
                } else {
                    var84 = 0.023912918;
                }
            }
        }
    } else {
        if (input[24] < 1.5327941) {
            var84 = -0.041008443;
        } else {
            var84 = 0.0045048343;
        }
    }
    float var85;
    if (input[23] < -0.8941875) {
        if (input[0] < -0.42562518) {
            if (input[15] < -1.0555485) {
                var85 = -0.012213427;
            } else {
                var85 = -0.037113827;
            }
        } else {
            if (input[30] < 0.30001095) {
                if (input[48] < -0.066432126) {
                    var85 = 0.05690242;
                } else {
                    var85 = -0.020139983;
                }
            } else {
                var85 = 0.05477655;
            }
        }
    } else {
        var85 = -0.040918637;
    }
    float var86;
    if (input[3] < -0.70626587) {
        if (input[0] < -0.42562518) {
            var86 = -0.030507287;
        } else {
            if (input[8] < 0.017844431) {
                var86 = 0.008411122;
            } else {
                var86 = 0.054231625;
            }
        }
    } else {
        if (input[11] < -1.0959502) {
            var86 = 0.0075076073;
        } else {
            var86 = -0.040873975;
        }
    }
    float var87;
    if (input[23] < -0.78245485) {
        if (input[0] < -0.6969044) {
            var87 = -0.037417997;
        } else {
            if (input[2] < -1.1119885) {
                var87 = -0.024809388;
            } else {
                if (input[44] < 0.12616456) {
                    var87 = 0.017683981;
                } else {
                    var87 = 0.05313601;
                }
            }
        }
    } else {
        var87 = -0.04061621;
    }
    float var88;
    if (input[11] < -0.6652719) {
        if (input[59] < 0.7372797) {
            if (input[49] < 0.16346198) {
                var88 = -0.03947812;
            } else {
                var88 = 0.032392245;
            }
        } else {
            if (input[33] < -0.15370698) {
                var88 = 0.0050344774;
            } else {
                var88 = 0.051925924;
            }
        }
    } else {
        var88 = -0.040350538;
    }
    float var89;
    if (input[59] < 0.7372797) {
        if (input[53] < -1.0584376) {
            var89 = 0.011070393;
        } else {
            var89 = -0.04076157;
        }
    } else {
        if (input[11] < -0.6652719) {
            if (input[33] < -0.15370698) {
                var89 = 0.007975706;
            } else {
                var89 = 0.05049257;
            }
        } else {
            var89 = -0.035362273;
        }
    }
    float var90;
    if (input[11] < -1.0104579) {
        if (input[0] < -0.6969044) {
            var90 = -0.03647777;
        } else {
            if (input[8] < 0.034591336) {
                if (input[5] < -0.26521853) {
                    var90 = -0.0196721;
                } else {
                    var90 = 0.021766433;
                }
            } else {
                if (input[25] < -0.43402728) {
                    var90 = 0.05088706;
                } else {
                    var90 = 0.015657865;
                }
            }
        }
    } else {
        if (input[24] < 1.2386882) {
            var90 = -0.040263142;
        } else {
            var90 = 0.0;
        }
    }
    float var91;
    if (input[11] < -0.99581) {
        if (input[49] < 0.170385) {
            if (input[8] < 1.1223603) {
                var91 = -0.03530483;
            } else {
                var91 = 0.04041659;
            }
        } else {
            if (input[26] < 0.46591413) {
                var91 = 0.049194414;
            } else {
                var91 = 0.011125663;
            }
        }
    } else {
        if (input[30] < 1.0268056) {
            var91 = -0.039912425;
        } else {
            var91 = -0.01159571;
        }
    }
    float var92;
    if (input[3] < -0.70626587) {
        if (input[0] < -0.42562518) {
            var92 = -0.02751772;
        } else {
            if (input[21] < -0.116501205) {
                var92 = 0.013212141;
            } else {
                if (input[7] < -0.68538004) {
                    var92 = 0.050440587;
                } else {
                    var92 = 0.025474476;
                }
            }
        }
    } else {
        if (input[11] < -1.0698225) {
            var92 = 0.0005899614;
        } else {
            var92 = -0.04002278;
        }
    }
    float var93;
    if (input[23] < -0.78245485) {
        if (input[45] < -0.6969044) {
            var93 = -0.035375353;
        } else {
            if (input[59] < 0.7372797) {
                if (input[53] < -1.0650369) {
                    var93 = 0.036497537;
                } else {
                    var93 = -0.022186173;
                }
            } else {
                var93 = 0.048324466;
            }
        }
    } else {
        if (input[39] < -1.4813721) {
            var93 = -0.011955137;
        } else {
            var93 = -0.039607927;
        }
    }
    float var94;
    if (input[59] < 0.8355011) {
        if (input[11] < -1.2352983) {
            var94 = 0.01878247;
        } else {
            if (input[46] < 1.6434278) {
                var94 = -0.040017746;
            } else {
                var94 = -0.011262648;
            }
        }
    } else {
        if (input[11] < -0.6652719) {
            if (input[52] < -0.44167978) {
                var94 = 0.014465587;
            } else {
                var94 = 0.04731887;
            }
        } else {
            var94 = -0.032449745;
        }
    }
    float var95;
    if (input[59] < 0.7372797) {
        if (input[53] < -1.0875659) {
            var95 = 0.012451411;
        } else {
            if (input[27] < -0.7595311) {
                var95 = -0.008689395;
            } else {
                var95 = -0.039832484;
            }
        }
    } else {
        if (input[11] < -0.6652719) {
            if (input[33] < -0.10776324) {
                var95 = 0.008584705;
            } else {
                var95 = 0.046474427;
            }
        } else {
            var95 = -0.032342482;
        }
    }
    float var96;
    if (input[3] < -0.70626587) {
        if (input[0] < -0.40904632) {
            var96 = -0.03559287;
        } else {
            if (input[49] < 0.088251166) {
                var96 = 0.00468142;
            } else {
                if (input[34] < -0.59923244) {
                    var96 = 0.04878925;
                } else {
                    var96 = 0.015702436;
                }
            }
        }
    } else {
        if (input[11] < -1.0698225) {
            var96 = 0.0020005205;
        } else {
            var96 = -0.039406154;
        }
    }
    float var97;
    if (input[59] < -1.3609995) {
        if (input[11] < -0.84753674) {
            if (input[0] < -0.43491647) {
                var97 = 0.3032535;
            } else {
                var97 = 0.1425723;
            }
        } else {
            var97 = -0.034849633;
        }
    } else {
        if (input[0] < -1.6196637) {
            var97 = 0.22262277;
        } else {
            if (input[32] < -1.0443382) {
                if (input[0] < -0.40904632) {
                    var97 = 0.16226462;
                } else {
                    var97 = -0.043719035;
                }
            } else {
                var97 = -0.04539092;
            }
        }
    }
    float var98;
    if (input[59] < -1.3609995) {
        if (input[0] < 0.16024558) {
            if (input[49] < -0.40760702) {
                var98 = 0.23264864;
            } else {
                var98 = 0.10442145;
            }
        } else {
            var98 = -0.015627908;
        }
    } else {
        if (input[0] < -1.6196637) {
            var98 = 0.18331817;
        } else {
            if (input[3] < -1.006269) {
                if (input[8] < 0.22525862) {
                    var98 = 0.13922933;
                } else {
                    var98 = -0.041763157;
                }
            } else {
                if (input[24] < 1.9376651) {
                    var98 = -0.04508097;
                } else {
                    var98 = -0.014009835;
                }
            }
        }
    }
    float var99;
    if (input[59] < -1.1804965) {
        if (input[23] < -0.97675043) {
            if (input[49] < 0.07796102) {
                var99 = 0.19187158;
            } else {
                var99 = 0.07509604;
            }
        } else {
            var99 = -0.030337406;
        }
    } else {
        if (input[0] < -1.4876128) {
            var99 = 0.109282;
        } else {
            if (input[7] < -0.97810954) {
                var99 = 0.0035278767;
            } else {
                if (input[36] < 1.9772198) {
                    var99 = -0.04362754;
                } else {
                    var99 = -0.011667835;
                }
            }
        }
    }
    float var100;
    if (input[59] < -1.1804965) {
        if (input[11] < -0.84753674) {
            if (input[45] < -0.18189454) {
                var100 = 0.15910682;
            } else {
                var100 = 0.036605466;
            }
        } else {
            var100 = -0.0393328;
        }
    } else {
        if (input[45] < -1.7354128) {
            var100 = 0.13410205;
        } else {
            if (input[11] < -1.115948) {
                if (input[45] < -0.23301058) {
                    var100 = 0.095221184;
                } else {
                    var100 = -0.04272857;
                }
            } else {
                var100 = -0.04446161;
            }
        }
    }
    float var101;
    if (input[23] < -0.97675043) {
        if (input[30] < 0.30001095) {
            if (input[0] < -0.031059813) {
                var101 = 0.14082333;
            } else {
                var101 = 0.036282938;
            }
        } else {
            if (input[49] < 0.43401536) {
                var101 = 0.004447276;
            } else {
                var101 = -0.04224783;
            }
        }
    } else {
        if (input[24] < 1.7646202) {
            var101 = -0.04421699;
        } else {
            var101 = 0.00433793;
        }
    }
    float var102;
    if (input[23] < -0.97675043) {
        if (input[0] < -0.24947475) {
            if (input[14] < -1.4721456) {
                var102 = 0.03952955;
            } else {
                var102 = 0.12521027;
            }
        } else {
            if (input[8] < 0.0104375165) {
                var102 = 0.041142028;
            } else {
                var102 = -0.042168725;
            }
        }
    } else {
        if (input[32] < -0.922231) {
            var102 = -0.0160955;
        } else {
            var102 = -0.04393239;
        }
    }
    float var103;
    if (input[59] < -1.1804965) {
        if (input[32] < -0.8672156) {
            if (input[45] < -0.031059813) {
                var103 = 0.11114225;
            } else {
                var103 = 0.021876538;
            }
        } else {
            var103 = -0.03791072;
        }
    } else {
        if (input[45] < -1.7354128) {
            var103 = 0.10045816;
        } else {
            if (input[32] < -1.1241777) {
                if (input[45] < -0.40904632) {
                    var103 = 0.095487274;
                } else {
                    var103 = -0.041192215;
                }
            } else {
                var103 = -0.043674726;
            }
        }
    }
    float var104;
    if (input[59] < -1.1804965) {
        if (input[11] < -0.84753674) {
            if (input[41] < 1.0350983) {
                var104 = 0.021359226;
            } else {
                var104 = 0.10139334;
            }
        } else {
            var104 = -0.0379569;
        }
    } else {
        if (input[0] < -1.7354128) {
            var104 = 0.10371738;
        } else {
            if (input[32] < -1.1241777) {
                if (input[0] < -0.40904632) {
                    var104 = 0.0969189;
                } else {
                    var104 = -0.041200366;
                }
            } else {
                var104 = -0.043422204;
            }
        }
    }
    float var105;
    if (input[59] < -1.1804965) {
        if (input[11] < -0.84753674) {
            if (input[49] < 0.07796102) {
                var105 = 0.093970306;
            } else {
                var105 = 0.032561827;
            }
        } else {
            var105 = -0.036584947;
        }
    } else {
        if (input[45] < -1.4876128) {
            var105 = 0.065206096;
        } else {
            if (input[7] < -0.97810954) {
                var105 = 0.0058608917;
            } else {
                if (input[54] < 2.7161992) {
                    var105 = -0.04252418;
                } else {
                    var105 = -0.014833821;
                }
            }
        }
    }
    float var106;
    if (input[23] < -0.98171455) {
        if (input[41] < 1.0350983) {
            if (input[0] < -0.04046143) {
                var106 = 0.037962936;
            } else {
                var106 = -0.041536823;
            }
        } else {
            if (input[24] < -0.38418317) {
                var106 = 0.015651584;
            } else {
                var106 = 0.0879115;
            }
        }
    } else {
        if (input[53] < -0.8374534) {
            var106 = -0.015423634;
        } else {
            var106 = -0.042981487;
        }
    }
    float var107;
    if (input[32] < -1.0000576) {
        if (input[0] < -0.24947475) {
            if (input[40] < -0.23934864) {
                var107 = 0.03812357;
            } else {
                var107 = 0.084594265;
            }
        } else {
            if (input[49] < -0.18197209) {
                var107 = 0.03754146;
            } else {
                var107 = -0.041248813;
            }
        }
    } else {
        if (input[59] < -1.3372304) {
            var107 = -0.014883773;
        } else {
            var107 = -0.0427488;
        }
    }
    float var108;
    if (input[59] < -1.1804965) {
        if (input[23] < -0.7479387) {
            if (input[49] < 0.12038574) {
                var108 = 0.0778168;
            } else {
                var108 = 0.019570379;
            }
        } else {
            var108 = -0.036202267;
        }
    } else {
        if (input[0] < -1.7354128) {
            var108 = 0.07027241;
        } else {
            if (input[56] < 0.51595825) {
                if (input[3] < -1.0628262) {
                    var108 = -0.01907239;
                } else {
                    var108 = -0.042512007;
                }
            } else {
                if (input[39] < 0.5490058) {
                    var108 = -0.03381838;
                } else {
                    var108 = 0.038815066;
                }
            }
        }
    }
    float var109;
    if (input[59] < -1.1804965) {
        if (input[32] < -0.8672156) {
            if (input[49] < 0.12038574) {
                var109 = 0.07355736;
            } else {
                var109 = 0.02230516;
            }
        } else {
            var109 = -0.03537889;
        }
    } else {
        if (input[0] < -1.7354128) {
            var109 = 0.0746798;
        } else {
            if (input[3] < -1.0628262) {
                if (input[51] < -0.9082454) {
                    var109 = -0.037305508;
                } else {
                    var109 = 0.0515617;
                }
            } else {
                if (input[48] < 1.9401476) {
                    var109 = -0.042323;
                } else {
                    var109 = -0.0141550815;
                }
            }
        }
    }
    float var110;
    if (input[59] < -1.1804965) {
        if (input[0] < 0.16024558) {
            if (input[32] < -1.0067668) {
                var110 = 0.06859156;
            } else {
                var110 = 0.01278694;
            }
        } else {
            var110 = -0.026003258;
        }
    } else {
        if (input[0] < -1.4876128) {
            var110 = 0.05651377;
        } else {
            if (input[32] < -1.1241777) {
                if (input[8] < 0.19403116) {
                    var110 = 0.060348123;
                } else {
                    var110 = -0.039653633;
                }
            } else {
                var110 = -0.042114742;
            }
        }
    }
    float var111;
    if (input[23] < -0.97675043) {
        if (input[41] < 1.0350983) {
            if (input[0] < -0.23301058) {
                var111 = 0.044853635;
            } else {
                var111 = -0.04020921;
            }
        } else {
            if (input[38] < -1.3745528) {
                var111 = 0.019348446;
            } else {
                var111 = 0.06780569;
            }
        }
    } else {
        if (input[5] < 1.7384266) {
            var111 = -0.04200571;
        } else {
            var111 = -0.016148321;
        }
    }
    float var112;
    if (input[23] < -0.97675043) {
        if (input[45] < 0.16024558) {
            if (input[59] < -0.5735079) {
                var112 = 0.06488209;
            } else {
                if (input[37] < -0.11230024) {
                    var112 = 0.051880654;
                } else {
                    var112 = -0.021636691;
                }
            }
        } else {
            var112 = -0.03406235;
        }
    } else {
        var112 = -0.0418254;
    }
    float var113;
    if (input[32] < -1.0000576) {
        if (input[45] < -0.18189454) {
            if (input[8] < 0.30252892) {
                var113 = 0.062810786;
            } else {
                var113 = 0.023257101;
            }
        } else {
            if (input[41] < 1.0350983) {
                var113 = -0.03997963;
            } else {
                var113 = 0.029047415;
            }
        }
    } else {
        if (input[24] < 1.5478532) {
            var113 = -0.041563757;
        } else {
            var113 = -0.015123453;
        }
    }
    float var114;
    if (input[11] < -0.84753674) {
        if (input[30] < 0.30001095) {
            if (input[0] < -0.031059813) {
                var114 = 0.060194816;
            } else {
                var114 = 0.0051416755;
            }
        } else {
            if (input[38] < 1.0596648) {
                var114 = -0.039045732;
            } else {
                var114 = -0.0029946917;
            }
        }
    } else {
        var114 = -0.041420322;
    }
    float var115;
    if (input[23] < -0.97675043) {
        if (input[21] < 0.26824376) {
            if (input[49] < -0.35514072) {
                var115 = 0.05789526;
            } else {
                if (input[36] < 0.6999876) {
                    var115 = -0.0047923317;
                } else {
                    var115 = 0.04201372;
                }
            }
        } else {
            if (input[16] < -0.44754934) {
                var115 = 0.02125982;
            } else {
                var115 = -0.038262468;
            }
        }
    } else {
        if (input[59] < -1.3235204) {
            var115 = -0.00043427825;
        } else {
            var115 = -0.041233197;
        }
    }
    float var116;
    if (input[32] < -0.93564934) {
        if (input[0] < 0.16024558) {
            if (input[21] < 0.26824376) {
                var116 = 0.05668678;
            } else {
                var116 = 0.004718572;
            }
        } else {
            var116 = -0.033359364;
        }
    } else {
        if (input[3] < -0.73502827) {
            var116 = -0.016119339;
        } else {
            var116 = -0.041058864;
        }
    }
    float var117;
    if (input[32] < -0.93564934) {
        if (input[49] < -0.20180823) {
            if (input[24] < -0.29811648) {
                var117 = 0.001978887;
            } else {
                var117 = 0.055569105;
            }
        } else {
            if (input[0] < 0.0014026708) {
                var117 = 0.020082189;
            } else {
                var117 = -0.038360752;
            }
        }
    } else {
        var117 = -0.040954575;
    }
    float var118;
    if (input[23] < -0.97675043) {
        if (input[8] < 0.19403116) {
            if (input[54] < -1.1464674) {
                var118 = 0.020294687;
            } else {
                var118 = 0.053788587;
            }
        } else {
            if (input[38] < 1.4720736) {
                var118 = -0.038751233;
            } else {
                var118 = 0.032388847;
            }
        }
    } else {
        var118 = -0.039655197;
    }
    float var119;
    if (input[32] < -0.93564934) {
        if (input[0] < -0.18189454) {
            if (input[40] < -0.23931728) {
                var119 = 0.011459257;
            } else {
                var119 = 0.052962087;
            }
        } else {
            if (input[58] < 0.6001593) {
                var119 = -0.038537614;
            } else {
                var119 = 0.005737203;
            }
        }
    } else {
        var119 = -0.039351325;
    }
    float var120;
    if (input[32] < -0.8672156) {
        if (input[0] < -0.18189454) {
            if (input[21] < 0.26824376) {
                var120 = 0.05189387;
            } else {
                var120 = 0.013078717;
            }
        } else {
            if (input[49] < -0.18654215) {
                var120 = 0.027290158;
            } else {
                var120 = -0.03873516;
            }
        }
    } else {
        var120 = -0.040479388;
    }
    float var121;
    if (input[59] < -1.1804965) {
        if (input[0] < 0.16024558) {
            var121 = 0.049407452;
        } else {
            var121 = -0.01788051;
        }
    } else {
        if (input[0] < -1.3518617) {
            var121 = 0.035853345;
        } else {
            if (input[3] < -0.9580146) {
                if (input[21] < 0.24708556) {
                    var121 = 0.026140742;
                } else {
                    var121 = -0.036082324;
                }
            } else {
                var121 = -0.040438227;
            }
        }
    }
    float var122;
    if (input[23] < -0.7479387) {
        if (input[59] < -0.42982113) {
            if (input[49] < 0.12038574) {
                var122 = 0.050263602;
            } else {
                var122 = 0.013814029;
            }
        } else {
            if (input[0] < -0.8353601) {
                var122 = 0.0349;
            } else {
                var122 = -0.03858558;
            }
        }
    } else {
        var122 = -0.04015428;
    }
    float var123;
    if (input[32] < -1.0443382) {
        if (input[0] < 0.31106913) {
            if (input[59] < -0.42982113) {
                var123 = 0.049811043;
            } else {
                var123 = 0.013729288;
            }
        } else {
            var123 = -0.035110433;
        }
    } else {
        var123 = -0.03884956;
    }
    float var124;
    if (input[32] < -0.8672156) {
        if (input[0] < -0.031059813) {
            if (input[21] < 0.26824376) {
                var124 = 0.04829673;
            } else {
                var124 = 0.0054924586;
            }
        } else {
            if (input[49] < 0.22318535) {
                var124 = 0.0075081415;
            } else {
                var124 = -0.037052058;
            }
        }
    } else {
        var124 = -0.03987044;
    }
    float var125;
    if (input[32] < -0.8672156) {
        if (input[45] < -0.031059813) {
            if (input[8] < 0.22525862) {
                var125 = 0.04833367;
            } else {
                var125 = 0.0060660657;
            }
        } else {
            if (input[4] < 0.35868734) {
                var125 = -0.036983225;
            } else {
                var125 = 0.0069259247;
            }
        }
    } else {
        var125 = -0.039741285;
    }
    float var126;
    if (input[32] < -0.93564934) {
        if (input[0] < -0.031059813) {
            if (input[27] < 0.4328328) {
                var126 = 0.046101075;
            } else {
                var126 = 0.01055002;
            }
        } else {
            var126 = -0.031764362;
        }
    } else {
        var126 = -0.038048588;
    }
    float var127;
    if (input[23] < -0.97675043) {
        if (input[8] < 0.19403116) {
            if (input[41] < 1.0350983) {
                var127 = 0.01668012;
            } else {
                var127 = 0.046855897;
            }
        } else {
            if (input[12] < -1.1337913) {
                var127 = 0.0078122946;
            } else {
                var127 = -0.035015725;
            }
        }
    } else {
        if (input[5] < 1.2337681) {
            var127 = -0.03943503;
        } else {
            var127 = -0.0093158055;
        }
    }
    float var128;
    if (input[32] < -0.93564934) {
        if (input[45] < 0.16024558) {
            if (input[27] < 0.4328328) {
                var128 = 0.043959487;
            } else {
                var128 = 0.0037322482;
            }
        } else {
            var128 = -0.027608765;
        }
    } else {
        var128 = -0.03946383;
    }
    float var129;
    if (input[10] < -1.0414488) {
        if (input[23] < -0.34179664) {
            var129 = 0.29401082;
        } else {
            if (input[10] < -1.8806826) {
                var129 = 0.004726154;
            } else {
                var129 = -0.04071946;
            }
        }
    } else {
        if (input[10] < -0.39188728) {
            if (input[23] < -0.40366513) {
                var129 = 0.16724767;
            } else {
                var129 = -0.043007996;
            }
        } else {
            if (input[1] < 1.2885458) {
                var129 = -0.04538844;
            } else {
                var129 = -0.0145723075;
            }
        }
    }
    float var130;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[18] < 1.7714845) {
                var130 = -0.045116566;
            } else {
                var130 = -0.015235826;
            }
        } else {
            var130 = 0.028486801;
        }
    } else {
        if (input[20] < -0.5547873) {
            if (input[39] < -0.37588534) {
                var130 = 0.1168256;
            } else {
                var130 = 0.23500383;
            }
        } else {
            var130 = -0.04087419;
        }
    }
    float var131;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[55] < 2.1477666) {
                var131 = -0.04478326;
            } else {
                var131 = -0.01395448;
            }
        } else {
            var131 = 0.012025399;
        }
    } else {
        if (input[60] < -0.64189357) {
            if (input[31] < -0.2691179) {
                var131 = 0.18770725;
            } else {
                var131 = 0.050834578;
            }
        } else {
            var131 = -0.039252304;
        }
    }
    float var132;
    if (input[26] < 1.1497889) {
        if (input[17] < 1.4970142) {
            if (input[18] < 1.0998394) {
                if (input[2] < -1.5023937) {
                    var132 = -0.015162455;
                } else {
                    var132 = -0.044511583;
                }
            } else {
                if (input[28] < -0.12886131) {
                    var132 = -0.036524843;
                } else {
                    var132 = 0.0049792537;
                }
            }
        } else {
            var132 = 0.04279568;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[1] < -0.051293015) {
                var132 = 0.07463703;
            } else {
                var132 = 0.1612624;
            }
        } else {
            var132 = -0.039004162;
        }
    }
    float var133;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[20] < 1.0814372) {
                var133 = -0.04425369;
            } else {
                var133 = -0.015622536;
            }
        } else {
            var133 = 0.009160083;
        }
    } else {
        if (input[20] < -0.40653127) {
            var133 = 0.13845193;
        } else {
            var133 = -0.039860826;
        }
    }
    float var134;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[20] < 1.0814372) {
                var134 = -0.043975454;
            } else {
                var134 = -0.013504171;
            }
        } else {
            var134 = 0.014136768;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[14] < -1.3059407) {
                var134 = 0.054787405;
            } else {
                var134 = 0.12265412;
            }
        } else {
            var134 = -0.03902337;
        }
    }
    float var135;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[44] < 1.7204927) {
                var135 = -0.043704167;
            } else {
                var135 = -0.015784645;
            }
        } else {
            var135 = 0.00068048324;
        }
    } else {
        if (input[20] < -0.5547873) {
            var135 = 0.108253926;
        } else {
            var135 = -0.039159957;
        }
    }
    float var136;
    if (input[20] < -0.40653127) {
        if (input[23] < -0.10015703) {
            var136 = 0.100188546;
        } else {
            var136 = -0.04178535;
        }
    } else {
        if (input[22] < -0.8922246) {
            var136 = -0.01349834;
        } else {
            var136 = -0.043459848;
        }
    }
    float var137;
    if (input[26] < 1.0490817) {
        if (input[48] < 1.7889827) {
            var137 = -0.04327025;
        } else {
            var137 = 0.0040375246;
        }
    } else {
        if (input[31] < -0.12279747) {
            if (input[56] < -0.09132766) {
                var137 = 0.092530906;
            } else {
                var137 = -0.0040923893;
            }
        } else {
            var137 = -0.038284928;
        }
    }
    float var138;
    if (input[20] < -0.40653127) {
        if (input[28] < 0.034550775) {
            var138 = -0.041216962;
        } else {
            if (input[1] < -0.05797784) {
                var138 = 0.014156107;
            } else {
                var138 = 0.08758886;
            }
        }
    } else {
        if (input[13] < 0.9516432) {
            var138 = -0.042973764;
        } else {
            var138 = -0.012418444;
        }
    }
    float var139;
    if (input[26] < 1.1497889) {
        if (input[52] < 1.4851758) {
            if (input[55] < -1.29074) {
                var139 = -0.013228642;
            } else {
                var139 = -0.042879518;
            }
        } else {
            var139 = 0.037400328;
        }
    } else {
        if (input[60] < -0.5939551) {
            if (input[31] < -0.2691179) {
                var139 = 0.07967912;
            } else {
                var139 = 0.00791024;
            }
        } else {
            var139 = -0.03566887;
        }
    }
    float var140;
    if (input[26] < 1.1497889) {
        if (input[50] < 1.8624791) {
            if (input[44] < 1.7204927) {
                var140 = -0.0426031;
            } else {
                var140 = -0.0134251;
            }
        } else {
            var140 = 0.013744531;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[5] < -0.8001427) {
                var140 = 0.024268197;
            } else {
                var140 = 0.07755779;
            }
        } else {
            var140 = -0.037021745;
        }
    }
    float var141;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            var141 = -0.042370107;
        } else {
            var141 = 0.018327959;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[40] < -0.23768586) {
                var141 = 0.020995824;
            } else {
                var141 = 0.07273159;
            }
        } else {
            var141 = -0.03603859;
        }
    }
    float var142;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[18] < 1.2685561) {
                var142 = -0.04212173;
            } else {
                var142 = -0.012602411;
            }
        } else {
            var142 = -0.00761462;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[1] < -0.26360965) {
                var142 = 0.0073248977;
            } else {
                var142 = 0.0698629;
            }
        } else {
            var142 = -0.036340613;
        }
    }
    float var143;
    if (input[26] < 0.68676907) {
        if (input[48] < 1.4114534) {
            var143 = -0.041982073;
        } else {
            var143 = -0.0006350931;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[39] < -0.85273176) {
                var143 = 0.019778902;
            } else {
                var143 = 0.0684592;
            }
        } else {
            var143 = -0.037339915;
        }
    }
    float var144;
    if (input[26] < 0.68676907) {
        if (input[50] < 1.8624791) {
            if (input[29] < 1.5467732) {
                var144 = -0.04174229;
            } else {
                var144 = -0.011999307;
            }
        } else {
            var144 = -0.003199982;
        }
    } else {
        if (input[31] < -0.14532259) {
            if (input[57] < 0.55565715) {
                var144 = -0.010330268;
            } else {
                var144 = 0.0650147;
            }
        } else {
            var144 = -0.038775723;
        }
    }
    float var145;
    if (input[26] < 0.8382757) {
        if (input[48] < 1.4114534) {
            if (input[20] < 0.972387) {
                var145 = -0.041597553;
            } else {
                var145 = -0.013012892;
            }
        } else {
            var145 = 0.0019146578;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[36] < -1.0778732) {
                var145 = 0.0027538608;
            } else {
                var145 = 0.06303143;
            }
        } else {
            var145 = -0.03604101;
        }
    }
    float var146;
    if (input[26] < 0.68676907) {
        if (input[18] < 1.0998394) {
            var146 = -0.041445456;
        } else {
            var146 = -0.008876225;
        }
    } else {
        if (input[31] < -0.20585951) {
            if (input[56] < -0.09132766) {
                var146 = 0.061073374;
            } else {
                var146 = -0.011149256;
            }
        } else {
            var146 = -0.03109968;
        }
    }
    float var147;
    if (input[26] < 1.0490817) {
        if (input[48] < 1.3381797) {
            if (input[50] < -1.1872429) {
                var147 = -0.011927074;
            } else {
                var147 = -0.041279443;
            }
        } else {
            var147 = 0.012273853;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[40] < -0.23795713) {
                var147 = 0.0002667336;
            } else {
                var147 = 0.057749067;
            }
        } else {
            var147 = -0.03424081;
        }
    }
    float var148;
    if (input[26] < 0.68676907) {
        if (input[48] < 1.484786) {
            if (input[60] < 1.7924517) {
                var148 = -0.041100323;
            } else {
                var148 = -0.0118505;
            }
        } else {
            var148 = 0.0039967084;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[39] < -0.37588534) {
                var148 = 0.018380672;
            } else {
                var148 = 0.057685018;
            }
        } else {
            var148 = -0.036521472;
        }
    }
    float var149;
    if (input[26] < 0.68676907) {
        if (input[18] < 1.0998394) {
            var149 = -0.04093927;
        } else {
            var149 = -0.0041911225;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[36] < -0.7592914) {
                var149 = 0.006097985;
            } else {
                var149 = 0.056367543;
            }
        } else {
            var149 = -0.035457026;
        }
    }
    float var150;
    if (input[26] < 0.68676907) {
        if (input[48] < 1.484786) {
            if (input[44] < 1.6163054) {
                var150 = -0.040833157;
            } else {
                var150 = -0.011653573;
            }
        } else {
            var150 = 0.0039340956;
        }
    } else {
        if (input[31] < -0.12279747) {
            if (input[44] < -0.48481944) {
                var150 = 0.052793078;
            } else {
                var150 = -0.009045503;
            }
        } else {
            var150 = -0.03758255;
        }
    }
    float var151;
    if (input[31] < -0.20585951) {
        if (input[23] < -0.3084773) {
            if (input[44] < -0.48481944) {
                var151 = 0.05298707;
            } else {
                var151 = 0.00097441423;
            }
        } else {
            var151 = -0.03382365;
        }
    } else {
        var151 = -0.04112559;
    }
    float var152;
    if (input[26] < 1.0490817) {
        if (input[50] < 1.8624791) {
            if (input[14] < 1.6101936) {
                var152 = -0.040484294;
            } else {
                var152 = -0.011806996;
            }
        } else {
            var152 = 0.016877737;
        }
    } else {
        if (input[16] < -0.5741826) {
            var152 = -0.036570154;
        } else {
            if (input[44] < -0.5098537) {
                var152 = 0.050278638;
            } else {
                var152 = 0.0053616655;
            }
        }
    }
    float var153;
    if (input[31] < -0.12279747) {
        if (input[23] < -0.3084773) {
            if (input[44] < -0.4487795) {
                var153 = 0.05147393;
            } else {
                var153 = -0.010235434;
            }
        } else {
            if (input[22] < 0.28449056) {
                var153 = -0.03673242;
            } else {
                var153 = 0.0061332807;
            }
        }
    } else {
        var153 = -0.040862467;
    }
    float var154;
    if (input[6] < -0.20948663) {
        if (input[23] < -0.34179664) {
            if (input[32] < -0.46936044) {
                var154 = 0.017163629;
            } else {
                var154 = 0.049733747;
            }
        } else {
            if (input[18] < 0.5929481) {
                var154 = -0.036043026;
            } else {
                var154 = 0.016712578;
            }
        }
    } else {
        var154 = -0.040537275;
    }
    float var155;
    if (input[26] < 0.68676907) {
        if (input[33] < 0.9836344) {
            var155 = -0.040165868;
        } else {
            var155 = 0.0041274903;
        }
    } else {
        if (input[31] < -0.20585951) {
            if (input[57] < 0.5797762) {
                var155 = -0.001956673;
            } else {
                var155 = 0.049020965;
            }
        } else {
            var155 = -0.02951143;
        }
    }
    float var156;
    if (input[31] < -0.20585951) {
        if (input[26] < 0.68676907) {
            if (input[13] < 0.3645239) {
                var156 = -0.03468723;
            } else {
                var156 = 0.005149684;
            }
        } else {
            if (input[56] < -0.18172649) {
                var156 = 0.047681518;
            } else {
                var156 = -0.0060251486;
            }
        }
    } else {
        var156 = -0.040671557;
    }
    float var157;
    if (input[26] < 0.68676907) {
        if (input[9] < 1.0166664) {
            var157 = -0.03993064;
        } else {
            var157 = -0.013269572;
        }
    } else {
        if (input[20] < -0.40653127) {
            if (input[39] < -0.49986038) {
                var157 = 0.007034608;
            } else {
                var157 = 0.04867445;
            }
        } else {
            var157 = -0.033699512;
        }
    }
    float var158;
    if (input[10] < -0.8376479) {
        if (input[28] < 0.092410155) {
            var158 = -0.023272227;
        } else {
            var158 = 0.042750977;
        }
    } else {
        if (input[31] < -0.6915059) {
            if (input[42] < 0.5737559) {
                var158 = 0.02648532;
            } else {
                var158 = -0.03266383;
            }
        } else {
            var158 = -0.04089023;
        }
    }
    float var159;
    if (input[26] < 0.68676907) {
        if (input[50] < -0.9806958) {
            var159 = -0.0115633225;
        } else {
            var159 = -0.039687786;
        }
    } else {
        if (input[20] < -0.7818882) {
            if (input[36] < -0.7592914) {
                var159 = 0.002912658;
            } else {
                var159 = 0.046903472;
            }
        } else {
            var159 = -0.027229924;
        }
    }
    float var160;
    if (input[26] < 1.0490817) {
        if (input[13] < 0.9516432) {
            var160 = -0.03938081;
        } else {
            var160 = -0.009135291;
        }
    } else {
        if (input[16] < -0.5610567) {
            var160 = -0.03536823;
        } else {
            if (input[57] < 0.7665813) {
                var160 = 0.007631223;
            } else {
                var160 = 0.044885907;
            }
        }
    }
    float var161;
    if (input[1] < -0.9298498) {
        if (input[41] < 1.0350983) {
            if (input[10] < 0.4225149) {
                var161 = 0.02441846;
            } else {
                var161 = -0.04336656;
            }
        } else {
            if (input[26] < -0.63302064) {
                var161 = 0.30512232;
            } else {
                var161 = 0.1425723;
            }
        }
    } else {
        if (input[11] < 1.9024135) {
            var161 = -0.04538844;
        } else {
            var161 = -0.0145723075;
        }
    }
    float var162;
    if (input[1] < -0.9906934) {
        if (input[41] < 1.0350983) {
            if (input[10] < 0.4348441) {
                var162 = 0.004249132;
            } else {
                var162 = -0.043227743;
            }
        } else {
            var162 = 0.22441465;
        }
    } else {
        var162 = -0.045086846;
    }
    float var163;
    if (input[1] < -0.83187) {
        if (input[29] < 0.3036836) {
            if (input[22] < -0.5196888) {
                var163 = 0.07697533;
            } else {
                var163 = 0.19143131;
            }
        } else {
            if (input[22] < 0.6696987) {
                if (input[48] < -0.28986034) {
                    var163 = -0.014599892;
                } else {
                    var163 = -0.04244662;
                }
            } else {
                var163 = 0.008309172;
            }
        }
    } else {
        var163 = -0.04476687;
    }
    float var164;
    if (input[33] < -0.8128586) {
        if (input[29] < 0.3341593) {
            if (input[56] < 0.127682) {
                var164 = 0.0032634272;
            } else {
                var164 = 0.15655695;
            }
        } else {
            if (input[9] < -1.0614858) {
                if (input[60] < 1.8236184) {
                    var164 = -0.04189921;
                } else {
                    var164 = -0.014247472;
                }
            } else {
                var164 = 0.0033922305;
            }
        }
    } else {
        if (input[28] < -1.0924543) {
            var164 = -0.014539795;
        } else {
            var164 = -0.044482;
        }
    }
    float var165;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            var165 = 0.13824773;
        } else {
            if (input[10] < 0.41584063) {
                var165 = 0.021302985;
            } else {
                var165 = -0.04200779;
            }
        }
    } else {
        var165 = -0.044206064;
    }
    float var166;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            var166 = 0.12023848;
        } else {
            if (input[39] < -1.3652778) {
                var166 = 0.005539744;
            } else {
                var166 = -0.04205858;
            }
        }
    } else {
        var166 = -0.043932848;
    }
    float var167;
    if (input[1] < -0.83187) {
        if (input[50] < -0.41635093) {
            if (input[48] < -1.9679765) {
                var167 = 0.037006743;
            } else {
                var167 = 0.1110682;
            }
        } else {
            if (input[30] < -0.2692963) {
                var167 = 0.0038446642;
            } else {
                var167 = -0.041771412;
            }
        }
    } else {
        var167 = -0.043671675;
    }
    float var168;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            if (input[26] < -0.46024364) {
                var168 = 0.10160095;
            } else {
                var168 = 0.032798443;
            }
        } else {
            if (input[20] < 0.4842832) {
                var168 = 0.022825526;
            } else {
                var168 = -0.041345567;
            }
        }
    } else {
        var168 = -0.0434029;
    }
    float var169;
    if (input[1] < -0.83187) {
        if (input[10] < 0.40579617) {
            if (input[44] < -0.38182953) {
                var169 = -0.0018077357;
            } else {
                var169 = 0.09314888;
            }
        } else {
            var169 = -0.04169177;
        }
    } else {
        var169 = -0.043165427;
    }
    float var170;
    if (input[1] < -0.9298498) {
        if (input[50] < -0.37762055) {
            if (input[23] < -0.06818463) {
                var170 = 0.037845425;
            } else {
                var170 = 0.08833291;
            }
        } else {
            if (input[34] < -0.7495802) {
                var170 = -0.0135387955;
            } else {
                var170 = -0.040647402;
            }
        }
    } else {
        var170 = -0.04294089;
    }
    float var171;
    if (input[1] < -0.83187) {
        if (input[29] < 0.3341593) {
            if (input[56] < 0.15947962) {
                var171 = 0.019016765;
            } else {
                var171 = 0.08235202;
            }
        } else {
            if (input[2] < 0.4400781) {
                var171 = -0.041061006;
            } else {
                var171 = -0.013996657;
            }
        }
    } else {
        var171 = -0.042711366;
    }
    float var172;
    if (input[1] < -0.83187) {
        if (input[29] < 0.3341593) {
            if (input[21] < -0.19674422) {
                var172 = 0.025815738;
            } else {
                var172 = 0.07677472;
            }
        } else {
            if (input[18] < -0.3937903) {
                var172 = -0.014156263;
            } else {
                var172 = -0.04060708;
            }
        }
    } else {
        var172 = -0.042513166;
    }
    float var173;
    if (input[5] < -0.8001427) {
        if (input[10] < 0.40579617) {
            if (input[23] < -0.13356446) {
                var173 = -0.0012292381;
            } else {
                var173 = 0.07278193;
            }
        } else {
            if (input[38] < 0.48631606) {
                var173 = -0.039866798;
            } else {
                var173 = -0.0133774895;
            }
        }
    } else {
        var173 = -0.042413857;
    }
    float var174;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            if (input[23] < -0.08472959) {
                var174 = 0.028767144;
            } else {
                var174 = 0.070315056;
            }
        } else {
            if (input[8] < -0.22700688) {
                var174 = 0.0024683466;
            } else {
                var174 = -0.039757483;
            }
        }
    } else {
        var174 = -0.042088326;
    }
    float var175;
    if (input[1] < -0.83187) {
        if (input[41] < 1.0350983) {
            if (input[29] < 0.3341593) {
                var175 = 0.021962017;
            } else {
                var175 = -0.039340165;
            }
        } else {
            if (input[23] < -0.11413464) {
                var175 = 0.013983198;
            } else {
                var175 = 0.0674188;
            }
        }
    } else {
        var175 = -0.041909207;
    }
    float var176;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            if (input[27] < 1.669971) {
                var176 = 0.0647726;
            } else {
                var176 = 0.02460646;
            }
        } else {
            if (input[7] < -0.7278001) {
                var176 = 0.0049615307;
            } else {
                var176 = -0.039343216;
            }
        }
    } else {
        var176 = -0.04173111;
    }
    float var177;
    if (input[50] < -0.40402752) {
        if (input[1] < -0.9298498) {
            if (input[24] < -1.4265935) {
                var177 = 0.021734834;
            } else {
                var177 = 0.06163744;
            }
        } else {
            var177 = -0.03842627;
        }
    } else {
        var177 = -0.041767787;
    }
    float var178;
    if (input[1] < -0.83187) {
        if (input[10] < 0.40579617) {
            if (input[44] < -0.33138806) {
                var178 = 0.0013368423;
            } else {
                var178 = 0.059392437;
            }
        } else {
            var178 = -0.033176474;
        }
    } else {
        var178 = -0.04140871;
    }
    float var179;
    if (input[5] < -0.8001427) {
        if (input[29] < 0.3341593) {
            if (input[6] < -0.11324984) {
                var179 = 0.011218821;
            } else {
                var179 = 0.05662333;
            }
        } else {
            if (input[55] < 0.49218938) {
                var179 = -0.038771234;
            } else {
                var179 = -0.012729943;
            }
        }
    } else {
        var179 = -0.04045604;
    }
    float var180;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            if (input[6] < 0.30901963) {
                var180 = 0.05684491;
            } else {
                var180 = 0.018868726;
            }
        } else {
            if (input[21] < 0.009714586) {
                var180 = 0.003167051;
            } else {
                var180 = -0.038112495;
            }
        }
    } else {
        var180 = -0.0410708;
    }
    float var181;
    if (input[1] < -0.83187) {
        if (input[50] < -0.37762055) {
            if (input[48] < -1.9679765) {
                var181 = 0.01814778;
            } else {
                var181 = 0.05596308;
            }
        } else {
            if (input[10] < 0.35029468) {
                var181 = 0.019398218;
            } else {
                var181 = -0.03711008;
            }
        }
    } else {
        var181 = -0.04091731;
    }
    float var182;
    if (input[5] < -0.8001427) {
        if (input[10] < 0.40579617) {
            if (input[44] < -0.33138806) {
                var182 = -0.003153052;
            } else {
                var182 = 0.05312288;
            }
        } else {
            var182 = -0.030824313;
        }
    } else {
        var182 = -0.04003351;
    }
    float var183;
    if (input[1] < -0.83187) {
        if (input[10] < 0.40579617) {
            if (input[6] < -0.11324984) {
                var183 = 0.007893308;
            } else {
                var183 = 0.052444015;
            }
        } else {
            if (input[51] < -0.67396784) {
                var183 = 0.0026411526;
            } else {
                var183 = -0.036571935;
            }
        }
    } else {
        var183 = -0.040621147;
    }
    float var184;
    if (input[1] < -0.83187) {
        if (input[10] < 0.3126835) {
            if (input[21] < -0.23292953) {
                var184 = 0.012662063;
            } else {
                var184 = 0.051038623;
            }
        } else {
            if (input[2] < 0.28121933) {
                var184 = -0.037415158;
            } else {
                var184 = 0.005962645;
            }
        }
    } else {
        var184 = -0.04043436;
    }
    float var185;
    if (input[1] < -0.83187) {
        if (input[41] < 1.0350983) {
            if (input[7] < -0.6931615) {
                var185 = 0.003562462;
            } else {
                var185 = -0.038048886;
            }
        } else {
            if (input[23] < -0.06818463) {
                var185 = 0.0015397804;
            } else {
                var185 = 0.051955476;
            }
        }
    } else {
        var185 = -0.040328808;
    }
    float var186;
    if (input[5] < -0.8001427) {
        if (input[29] < 0.3036836) {
            if (input[30] < 0.36720186) {
                var186 = 0.04929877;
            } else {
                var186 = 0.017874619;
            }
        } else {
            if (input[48] < -0.07742693) {
                var186 = 0.0010370545;
            } else {
                var186 = -0.03483964;
            }
        }
    } else {
        var186 = -0.039456032;
    }
    float var187;
    if (input[1] < -0.9298498) {
        if (input[50] < -0.37762055) {
            if (input[23] < -0.06818463) {
                var187 = 0.005180604;
            } else {
                var187 = 0.04957516;
            }
        } else {
            if (input[7] < -0.6734219) {
                var187 = 0.0026350892;
            } else {
                var187 = -0.036632348;
            }
        }
    } else {
        var187 = -0.040082622;
    }
    float var188;
    if (input[1] < -0.83187) {
        if (input[41] < 1.0350983) {
            if (input[18] < 0.3235429) {
                var188 = -0.03514092;
            } else {
                var188 = 0.003545128;
            }
        } else {
            if (input[26] < -0.37478492) {
                var188 = 0.047549624;
            } else {
                var188 = 0.01022324;
            }
        }
    } else {
        var188 = -0.03985701;
    }
    float var189;
    if (input[1] < -0.9298498) {
        if (input[10] < 0.40579617) {
            if (input[42] < -0.05370465) {
                var189 = 0.016568553;
            } else {
                var189 = 0.047255833;
            }
        } else {
            var189 = -0.036771417;
        }
    } else {
        var189 = -0.039817546;
    }
    float var190;
    if (input[5] < -0.8001427) {
        if (input[41] < 1.0350983) {
            var190 = -0.027287403;
        } else {
            if (input[23] < -0.11413464) {
                var190 = -0.00057408516;
            } else {
                var190 = 0.047020387;
            }
        }
    } else {
        var190 = -0.03968798;
    }
    float var191;
    if (input[5] < -0.7529516) {
        if (input[29] < 0.3341593) {
            if (input[28] < -0.06456263) {
                var191 = 0.04680384;
            } else {
                var191 = 0.0141381025;
            }
        } else {
            if (input[34] < -0.65112233) {
                var191 = 0.0019653232;
            } else {
                var191 = -0.033513416;
            }
        }
    } else {
        var191 = -0.039852645;
    }
    float var192;
    if (input[5] < -0.7529516) {
        if (input[29] < 0.3341593) {
            if (input[44] < -0.2649419) {
                var192 = 0.0;
            } else {
                var192 = 0.045332402;
            }
        } else {
            if (input[2] < 0.045360032) {
                var192 = -0.034561142;
            } else {
                var192 = -0.005246353;
            }
        }
    } else {
        var192 = -0.039719813;
    }
    float var193;
    if (input[60] < 1.4122047) {
        if (input[24] < -1.4071983) {
            var193 = 0.053155556;
        } else {
            if (input[26] < -0.84687614) {
                var193 = -0.0028710281;
            } else {
                if (input[23] < 1.3528626) {
                    var193 = -0.045373287;
                } else {
                    var193 = -0.027911454;
                }
            }
        }
    } else {
        if (input[1] < -0.79900503) {
            var193 = 0.28997716;
        } else {
            var193 = -0.04020148;
        }
    }
    float var194;
    if (input[60] < 1.3118359) {
        if (input[4] < 1.3573761) {
            if (input[11] < 1.5436767) {
                if (input[19] < -1.0715033) {
                    var194 = -0.015062305;
                } else {
                    var194 = -0.04455778;
                }
            } else {
                if (input[34] < 0.47848192) {
                    var194 = 0.045617636;
                } else {
                    var194 = -0.03933672;
                }
            }
        } else {
            var194 = 0.053956468;
        }
    } else {
        if (input[1] < -0.79900503) {
            var194 = 0.22279231;
        } else {
            var194 = -0.04119689;
        }
    }
    float var195;
    if (input[60] < 1.4122047) {
        if (input[24] < -1.1567073) {
            if (input[50] < 0.37295732) {
                var195 = -0.04252798;
            } else {
                var195 = 0.1615324;
            }
        } else {
            var195 = -0.044218883;
        }
    } else {
        if (input[1] < -0.79900503) {
            var195 = 0.18170688;
        } else {
            var195 = -0.04011394;
        }
    }
    float var196;
    if (input[60] < 1.2591087) {
        if (input[4] < 1.3573761) {
            if (input[1] < -1.2987128) {
                if (input[42] < -0.10139378) {
                    var196 = 0.042265456;
                } else {
                    var196 = -0.042256728;
                }
            } else {
                var196 = -0.04450017;
            }
        } else {
            var196 = 0.044518;
        }
    } else {
        if (input[9] < -0.927924) {
            var196 = 0.15884928;
        } else {
            var196 = -0.041221622;
        }
    }
    float var197;
    if (input[60] < 1.3118359) {
        if (input[4] < 1.3467028) {
            if (input[50] < 0.6742997) {
                var197 = -0.04358989;
            } else {
                if (input[4] < 0.34357977) {
                    var197 = -0.040936623;
                } else {
                    var197 = 0.06303311;
                }
            }
        } else {
            var197 = 0.054970868;
        }
    } else {
        if (input[9] < -0.87430936) {
            if (input[50] < 0.0011081554) {
                var197 = 0.056967605;
            } else {
                var197 = 0.13854156;
            }
        } else {
            var197 = -0.040325046;
        }
    }
    float var198;
    if (input[60] < 1.2591087) {
        if (input[4] < 1.3573761) {
            if (input[1] < -1.2987128) {
                if (input[42] < -0.13103303) {
                    var198 = 0.06399618;
                } else {
                    var198 = -0.041824963;
                }
            } else {
                var198 = -0.04393529;
            }
        } else {
            var198 = 0.05045598;
        }
    } else {
        if (input[1] < -0.79900503) {
            var198 = 0.124220595;
        } else {
            var198 = -0.040198214;
        }
    }
    float var199;
    if (input[60] < 1.2591087) {
        if (input[1] < -1.2987128) {
            if (input[42] < -0.1431999) {
                var199 = 0.10033324;
            } else {
                if (input[56] < 0.51504016) {
                    var199 = -0.0413242;
                } else {
                    var199 = 0.0050116545;
                }
            }
        } else {
            var199 = -0.043687727;
        }
    } else {
        if (input[1] < -0.83187) {
            if (input[44] < 0.7980395) {
                var199 = 0.10854876;
            } else {
                var199 = 0.049070314;
            }
        } else {
            var199 = -0.039608113;
        }
    }
    float var200;
    if (input[60] < 1.3118359) {
        if (input[26] < -0.84687614) {
            var200 = 0.028604915;
        } else {
            if (input[23] < 1.3528626) {
                var200 = -0.0434757;
            } else {
                if (input[10] < 0.19488117) {
                    var200 = -0.03962615;
                } else {
                    var200 = 0.04300279;
                }
            }
        }
    } else {
        if (input[1] < -0.79900503) {
            if (input[50] < -0.098832645) {
                var200 = 0.044149347;
            } else {
                var200 = 0.10040581;
            }
        } else {
            var200 = -0.03842872;
        }
    }
    float var201;
    if (input[60] < 1.3796029) {
        if (input[4] < 1.3573761) {
            if (input[23] < 1.6188196) {
                if (input[50] < 1.4656208) {
                    var201 = -0.04323872;
                } else {
                    var201 = -0.009052732;
                }
            } else {
                if (input[42] < -0.1662494) {
                    var201 = 0.024878833;
                } else {
                    var201 = -0.033392448;
                }
            }
        } else {
            var201 = 0.051159367;
        }
    } else {
        if (input[9] < -0.84506565) {
            if (input[50] < -0.1338705) {
                var201 = 0.0342913;
            } else {
                var201 = 0.092525855;
            }
        } else {
            var201 = -0.038570605;
        }
    }
    float var202;
    if (input[1] < -0.79900503) {
        if (input[29] < 0.31015992) {
            if (input[19] < -0.225351) {
                var202 = -0.041709527;
            } else {
                var202 = -0.013794508;
            }
        } else {
            if (input[1] < -1.6387613) {
                var202 = 0.045666225;
            } else {
                var202 = 0.09086934;
            }
        }
    } else {
        var202 = -0.04297729;
    }
    float var203;
    if (input[60] < 1.2591087) {
        if (input[50] < 0.5952108) {
            if (input[19] < -1.022955) {
                var203 = -0.012930696;
            } else {
                var203 = -0.042768497;
            }
        } else {
            if (input[24] < -1.1567073) {
                var203 = 0.101518;
            } else {
                var203 = -0.039887637;
            }
        }
    } else {
        if (input[1] < -0.79900503) {
            if (input[50] < -0.1338705) {
                var203 = 0.011337576;
            } else {
                var203 = 0.08097912;
            }
        } else {
            var203 = -0.037746992;
        }
    }
    float var204;
    if (input[60] < 1.2591087) {
        if (input[50] < 0.6742997) {
            var204 = -0.042615965;
        } else {
            if (input[1] < -1.384095) {
                var204 = 0.08503893;
            } else {
                var204 = -0.038798228;
            }
        }
    } else {
        if (input[1] < -0.79900503) {
            if (input[50] < -0.1338705) {
                var204 = 0.027881285;
            } else {
                var204 = 0.0763675;
            }
        } else {
            var204 = -0.037651185;
        }
    }
    float var205;
    if (input[1] < -0.79900503) {
        if (input[41] < 1.0350983) {
            if (input[26] < -0.4280661) {
                var205 = 0.07654594;
            } else {
                var205 = 0.024788817;
            }
        } else {
            if (input[14] < -1.0389652) {
                var205 = 0.0015643961;
            } else {
                var205 = -0.041543208;
            }
        }
    } else {
        var205 = -0.042350862;
    }
    float var206;
    if (input[60] < 1.2591087) {
        if (input[24] < -1.1567073) {
            if (input[50] < 0.4603783) {
                var206 = -0.0389422;
            } else {
                var206 = 0.07424564;
            }
        } else {
            var206 = -0.04219503;
        }
    } else {
        if (input[1] < -0.79900503) {
            if (input[50] < -0.1338705) {
                var206 = 0.00869835;
            } else {
                var206 = 0.06915717;
            }
        } else {
            var206 = -0.036767572;
        }
    }
    float var207;
    if (input[1] < -0.79900503) {
        if (input[20] < 0.43412432) {
            var207 = -0.03973421;
        } else {
            if (input[41] < 1.0350983) {
                var207 = 0.0676247;
            } else {
                var207 = 0.009583387;
            }
        }
    } else {
        var207 = -0.04196291;
    }
    float var208;
    if (input[60] < 1.2591087) {
        if (input[50] < 0.5952108) {
            var208 = -0.041823387;
        } else {
            if (input[24] < -1.1567073) {
                var208 = 0.066378586;
            } else {
                var208 = -0.038305137;
            }
        }
    } else {
        if (input[9] < -0.927924) {
            var208 = 0.061964087;
        } else {
            var208 = -0.031028;
        }
    }
    float var209;
    if (input[1] < -0.79900503) {
        if (input[29] < 0.28685758) {
            if (input[14] < 0.8461741) {
                var209 = -0.039303023;
            } else {
                var209 = -0.012681482;
            }
        } else {
            if (input[50] < -0.1338705) {
                var209 = 0.022707919;
            } else {
                var209 = 0.06322502;
            }
        }
    } else {
        var209 = -0.041576628;
    }
    float var210;
    if (input[1] < -0.79900503) {
        if (input[41] < 1.0350983) {
            if (input[26] < -0.55050886) {
                var210 = 0.060534995;
            } else {
                var210 = 0.018239506;
            }
        } else {
            if (input[27] < 0.5506048) {
                var210 = -0.040524893;
            } else {
                var210 = -0.014489219;
            }
        }
    } else {
        var210 = -0.041413758;
    }
    float var211;
    if (input[60] < 1.3796029) {
        if (input[1] < -1.2987128) {
            if (input[42] < -0.18183595) {
                var211 = 0.056060996;
            } else {
                var211 = -0.033241756;
            }
        } else {
            var211 = -0.041270748;
        }
    } else {
        if (input[1] < -0.79900503) {
            if (input[50] < -0.098832645) {
                var211 = 0.015875803;
            } else {
                var211 = 0.05599375;
            }
        } else {
            var211 = -0.033929672;
        }
    }
    float var212;
    if (input[1] < -0.79900503) {
        if (input[20] < 0.43412432) {
            if (input[19] < -0.33692157) {
                var212 = -0.03775799;
            } else {
                var212 = -0.012867131;
            }
        } else {
            if (input[44] < 1.0982283) {
                var212 = 0.05754904;
            } else {
                var212 = 0.006378504;
            }
        }
    } else {
        var212 = -0.041055612;
    }
    float var213;
    if (input[9] < -0.927924) {
        if (input[20] < 0.43412432) {
            if (input[49] < 0.12865601) {
                var213 = -0.03805157;
            } else {
                var213 = -0.012632663;
            }
        } else {
            if (input[42] < 0.040903687) {
                var213 = 0.056612387;
            } else {
                var213 = 0.015226162;
            }
        }
    } else {
        var213 = -0.04024973;
    }
    float var214;
    if (input[9] < -0.95575446) {
        if (input[10] < 0.30689737) {
            if (input[3] < -0.24627025) {
                var214 = -0.012213396;
            } else {
                var214 = -0.037545457;
            }
        } else {
            if (input[52] < -1.1622915) {
                var214 = 0.016673198;
            } else {
                var214 = 0.05455319;
            }
        }
    } else {
        if (input[4] < 0.96888787) {
            var214 = -0.04080607;
        } else {
            var214 = -0.0019140984;
        }
    }
    float var215;
    if (input[1] < -0.79900503) {
        if (input[29] < 0.31015992) {
            if (input[14] < 0.6979323) {
                var215 = -0.037882626;
            } else {
                var215 = -0.012283486;
            }
        } else {
            if (input[50] < 0.0011081554) {
                var215 = 0.018534565;
            } else {
                var215 = 0.05407344;
            }
        }
    } else {
        var215 = -0.040621143;
    }
    float var216;
    if (input[1] < -0.79900503) {
        if (input[41] < 1.0350983) {
            if (input[26] < -0.55050886) {
                var216 = 0.051128004;
            } else {
                var216 = 0.013866993;
            }
        } else {
            if (input[19] < -0.3843664) {
                var216 = -0.039730106;
            } else {
                var216 = -0.002809594;
            }
        }
    } else {
        var216 = -0.0404671;
    }
    float var217;
    if (input[1] < -0.79900503) {
        if (input[29] < 0.31015992) {
            var217 = -0.030372113;
        } else {
            var217 = 0.050462835;
        }
    } else {
        var217 = -0.04037179;
    }
    float var218;
    if (input[9] < -0.84506565) {
        if (input[50] < -0.37762055) {
            var218 = -0.034020696;
        } else {
            if (input[60] < -0.043451138) {
                var218 = 0.0060464833;
            } else {
                var218 = 0.05112352;
            }
        }
    } else {
        var218 = -0.0402245;
    }
    float var219;
    if (input[1] < -0.79900503) {
        if (input[41] < 1.0350983) {
            if (input[39] < -1.4458901) {
                var219 = 0.017493518;
            } else {
                var219 = 0.049805302;
            }
        } else {
            if (input[24] < -1.3244766) {
                var219 = -0.001540281;
            } else {
                var219 = -0.038310155;
            }
        }
    } else {
        var219 = -0.04005175;
    }
    float var220;
    if (input[1] < -0.79900503) {
        if (input[50] < -0.26334447) {
            if (input[42] < -0.068903565) {
                var220 = 0.0012835492;
            } else {
                var220 = -0.037310544;
            }
        } else {
            if (input[39] < -1.4390734) {
                var220 = 0.014657807;
            } else {
                var220 = 0.049168307;
            }
        }
    } else {
        var220 = -0.0399084;
    }
    float var221;
    if (input[1] < -0.79900503) {
        if (input[20] < 0.43412432) {
            var221 = -0.029333679;
        } else {
            if (input[50] < -0.26334447) {
                var221 = -0.0009943489;
            } else {
                var221 = 0.048853245;
            }
        }
    } else {
        var221 = -0.039786533;
    }
    float var222;
    if (input[9] < -0.927924) {
        if (input[20] < 0.43412432) {
            var222 = -0.026776137;
        } else {
            if (input[13] < -0.7211892) {
                var222 = 0.017119287;
            } else {
                if (input[44] < 0.73290193) {
                    var222 = 0.048238624;
                } else {
                    var222 = 0.017017124;
                }
            }
        }
    } else {
        var222 = -0.037994385;
    }
    float var223;
    if (input[1] < -0.79900503) {
        if (input[50] < -0.40402752) {
            var223 = -0.03226772;
        } else {
            if (input[10] < 0.35029468) {
                var223 = 0.0030179669;
            } else {
                var223 = 0.045799654;
            }
        }
    } else {
        var223 = -0.039475426;
    }
    float var224;
    if (input[9] < -0.927924) {
        if (input[29] < 0.3341593) {
            if (input[54] < -0.21551748) {
                var224 = 0.0;
            } else {
                var224 = -0.034611933;
            }
        } else {
            if (input[15] < -1.0783321) {
                var224 = 0.012768674;
            } else {
                var224 = 0.046423335;
            }
        }
    } else {
        var224 = -0.03765695;
    }
    float var225;
    if (input[21] < -0.9592102) {
        if (input[20] < -0.24331747) {
            var225 = 0.3048142;
        } else {
            var225 = -0.027957894;
        }
    } else {
        if (input[22] < -1.1294011) {
            if (input[6] < -1.1886842) {
                var225 = -0.03629367;
            } else {
                var225 = 0.103187695;
            }
        } else {
            if (input[21] < -0.5426474) {
                var225 = 0.010697584;
            } else {
                var225 = -0.04488992;
            }
        }
    }
    float var226;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var226 = 0.23299387;
        } else {
            var226 = -0.04079379;
        }
    } else {
        if (input[44] < -1.5552143) {
            var226 = 0.057326753;
        } else {
            if (input[30] < -0.41548693) {
                if (input[25] < 0.9082453) {
                    var226 = -0.039675724;
                } else {
                    var226 = 0.05813833;
                }
            } else {
                var226 = -0.045096762;
            }
        }
    }
    float var227;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var227 = 0.18697003;
        } else {
            var227 = -0.030589497;
        }
    } else {
        if (input[44] < -1.5843248) {
            var227 = 0.063863665;
        } else {
            if (input[34] < 2.4157066) {
                var227 = -0.044278868;
            } else {
                var227 = -0.0036996764;
            }
        }
    }
    float var228;
    if (input[30] < -0.9316001) {
        if (input[60] < -0.6045751) {
            var228 = 0.15429449;
        } else {
            var228 = -0.026604569;
        }
    } else {
        if (input[44] < -1.7152543) {
            var228 = 0.07755463;
        } else {
            if (input[30] < -0.45141) {
                if (input[20] < -0.24331747) {
                    var228 = 0.08778628;
                } else {
                    var228 = -0.039156765;
                }
            } else {
                var228 = -0.044522636;
            }
        }
    }
    float var229;
    if (input[21] < -0.6813404) {
        if (input[10] < 0.032351684) {
            var229 = 0.13613024;
        } else {
            var229 = -0.031436052;
        }
    } else {
        if (input[30] < -0.4227336) {
            if (input[25] < 1.2022498) {
                var229 = -0.03972633;
            } else {
                var229 = 0.09694298;
            }
        } else {
            if (input[50] < 1.3026525) {
                var229 = -0.044251703;
            } else {
                var229 = -0.0139070535;
            }
        }
    }
    float var230;
    if (input[30] < -0.9316001) {
        if (input[20] < -0.10668654) {
            if (input[6] < -0.6445159) {
                var230 = 0.05431925;
            } else {
                var230 = 0.12142599;
            }
        } else {
            var230 = -0.021955192;
        }
    } else {
        if (input[22] < -1.3315183) {
            if (input[30] < -0.26384962) {
                var230 = 0.12878178;
            } else {
                var230 = -0.035610903;
            }
        } else {
            if (input[50] < 1.061437) {
                var230 = -0.043366507;
            } else {
                var230 = -0.013501812;
            }
        }
    }
    float var231;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var231 = 0.1099565;
        } else {
            var231 = -0.038688928;
        }
    } else {
        if (input[30] < -0.41548693) {
            if (input[22] < -0.40792823) {
                var231 = 0.096115574;
            } else {
                var231 = -0.039445095;
            }
        } else {
            if (input[60] < -1.1596022) {
                var231 = -0.01324939;
            } else {
                var231 = -0.04373402;
            }
        }
    }
    float var232;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var232 = 0.10005969;
        } else {
            var232 = -0.028259305;
        }
    } else {
        if (input[44] < -1.5552143) {
            var232 = 0.05609165;
        } else {
            if (input[34] < 2.2720115) {
                if (input[25] < 1.5940928) {
                    var232 = -0.04343333;
                } else {
                    var232 = -0.017900039;
                }
            } else {
                var232 = 0.02260393;
            }
        }
    }
    float var233;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.40653127) {
            var233 = 0.09179946;
        } else {
            var233 = -0.03758242;
        }
    } else {
        if (input[44] < -1.5552143) {
            var233 = 0.0676819;
        } else {
            if (input[30] < -0.41548693) {
                if (input[22] < -0.40792823) {
                    var233 = 0.06078252;
                } else {
                    var233 = -0.038119324;
                }
            } else {
                var233 = -0.043224342;
            }
        }
    }
    float var234;
    if (input[30] < -0.63971525) {
        if (input[20] < -0.10668654) {
            if (input[28] < 0.034550775) {
                var234 = 0.08830241;
            } else {
                var234 = 0.024192676;
            }
        } else {
            var234 = -0.027482433;
        }
    } else {
        if (input[44] < -1.7152543) {
            var234 = 0.06109668;
        } else {
            if (input[30] < -0.41548693) {
                var234 = -0.0014068059;
            } else {
                var234 = -0.042996846;
            }
        }
    }
    float var235;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var235 = 0.08000702;
        } else {
            var235 = -0.0369348;
        }
    } else {
        if (input[44] < -1.5843248) {
            var235 = 0.030996816;
        } else {
            if (input[30] < -0.45141) {
                if (input[38] < 0.13425976) {
                    var235 = -0.036096197;
                } else {
                    var235 = 0.024239874;
                }
            } else {
                var235 = -0.042763293;
            }
        }
    }
    float var236;
    if (input[30] < -0.63971525) {
        if (input[23] < -0.177403) {
            var236 = -0.03687421;
        } else {
            if (input[9] < 0.0735009) {
                if (input[24] < -0.91843784) {
                    var236 = 0.03604566;
                } else {
                    var236 = 0.0785978;
                }
            } else {
                var236 = 0.0055517624;
            }
        }
    } else {
        if (input[44] < -1.7152543) {
            var236 = 0.034038953;
        } else {
            if (input[28] < -1.0843734) {
                var236 = -0.013663908;
            } else {
                var236 = -0.042623304;
            }
        }
    }
    float var237;
    if (input[30] < -0.41548693) {
        if (input[20] < -0.24331747) {
            if (input[28] < 0.283382) {
                var237 = 0.07466839;
            } else {
                var237 = -0.021123128;
            }
        } else {
            var237 = -0.03152011;
        }
    } else {
        if (input[56] < -1.3797834) {
            var237 = 0.01613819;
        } else {
            var237 = -0.042377748;
        }
    }
    float var238;
    if (input[30] < -0.41548693) {
        if (input[20] < -0.24331747) {
            if (input[60] < -1.1031162) {
                var238 = -0.005629503;
            } else {
                var238 = 0.07079968;
            }
        } else {
            var238 = -0.031233754;
        }
    } else {
        if (input[20] < -1.7129209) {
            var238 = 0.021380682;
        } else {
            var238 = -0.042164177;
        }
    }
    float var239;
    if (input[21] < -0.6813404) {
        if (input[20] < -0.24331747) {
            var239 = 0.06499646;
        } else {
            var239 = -0.023499088;
        }
    } else {
        if (input[22] < -0.40792823) {
            if (input[8] < -0.2541213) {
                var239 = 0.062208418;
            } else {
                var239 = -0.038110938;
            }
        } else {
            var239 = -0.042047914;
        }
    }
    float var240;
    if (input[20] < -0.24331747) {
        if (input[23] < -0.3084773) {
            var240 = -0.038952798;
        } else {
            if (input[9] < 0.053152274) {
                var240 = 0.06571948;
            } else {
                var240 = 0.027720368;
            }
        }
    } else {
        if (input[8] < -0.9480583) {
            var240 = 0.0050252727;
        } else {
            var240 = -0.041807264;
        }
    }
    float var241;
    if (input[20] < -0.24331747) {
        if (input[28] < 0.283382) {
            if (input[5] < -0.4632205) {
                var241 = 0.02662336;
            } else {
                var241 = 0.06416287;
            }
        } else {
            if (input[36] < -0.647933) {
                var241 = 0.000060991475;
            } else {
                var241 = -0.03893688;
            }
        }
    } else {
        if (input[8] < -1.0818807) {
            var241 = 0.0026378573;
        } else {
            var241 = -0.04163778;
        }
    }
    float var242;
    if (input[30] < -0.25632364) {
        if (input[20] < -0.10668654) {
            if (input[28] < 0.283382) {
                var242 = 0.061457977;
            } else {
                var242 = -0.0073682736;
            }
        } else {
            if (input[54] < 0.22439578) {
                var242 = -0.037848264;
            } else {
                var242 = -0.012095092;
            }
        }
    } else {
        var242 = -0.041465;
    }
    float var243;
    if (input[21] < -0.5426474) {
        if (input[29] < -0.10014162) {
            var243 = 0.05590128;
        } else {
            var243 = -0.035157483;
        }
    } else {
        if (input[22] < -0.40792823) {
            if (input[30] < -0.25632364) {
                var243 = 0.053980052;
            } else {
                var243 = -0.03715959;
            }
        } else {
            var243 = -0.04131355;
        }
    }
    float var244;
    if (input[30] < -0.31094533) {
        if (input[20] < -0.10668654) {
            if (input[23] < 0.009161353) {
                var244 = 0.0010304545;
            } else {
                var244 = 0.057365008;
            }
        } else {
            var244 = -0.030172223;
        }
    } else {
        if (input[9] < -1.3211435) {
            var244 = -0.012128151;
        } else {
            var244 = -0.041082248;
        }
    }
    float var245;
    if (input[21] < -0.6813404) {
        if (input[32] < -0.34993684) {
            var245 = -0.023766868;
        } else {
            if (input[24] < -0.09519477) {
                var245 = 0.05516095;
            } else {
                var245 = 0.02451554;
            }
        }
    } else {
        if (input[50] < 0.99654365) {
            if (input[50] < 0.58905166) {
                var245 = -0.04106081;
            } else {
                var245 = -0.013461153;
            }
        } else {
            if (input[21] < -0.07697191) {
                var245 = 0.049100764;
            } else {
                var245 = -0.020216176;
            }
        }
    }
    float var246;
    if (input[21] < -0.5426474) {
        if (input[60] < -0.49349117) {
            var246 = 0.0516764;
        } else {
            var246 = -0.034090545;
        }
    } else {
        if (input[25] < 1.7325222) {
            if (input[52] < -1.0932596) {
                var246 = -0.012437173;
            } else {
                var246 = -0.040929746;
            }
        } else {
            var246 = -0.0035604807;
        }
    }
    float var247;
    if (input[8] < -0.65144384) {
        if (input[10] < 0.032351684) {
            if (input[6] < -0.6996912) {
                var247 = 0.012675279;
            } else {
                var247 = 0.052877788;
            }
        } else {
            var247 = -0.015865158;
        }
    } else {
        if (input[22] < -1.3315183) {
            var247 = 0.025328109;
        } else {
            if (input[43] < -1.4496639) {
                var247 = -0.014336401;
            } else {
                var247 = -0.04081035;
            }
        }
    }
    float var248;
    if (input[30] < -0.25632364) {
        if (input[24] < -0.024885423) {
            if (input[23] < 0.0035150002) {
                var248 = -0.0055475873;
            } else {
                if (input[5] < -0.63069135) {
                    var248 = 0.002713444;
                } else {
                    var248 = 0.054535933;
                }
            }
        } else {
            var248 = -0.036077928;
        }
    } else {
        var248 = -0.040529408;
    }
    float var249;
    if (input[30] < -0.25632364) {
        if (input[29] < -0.01246437) {
            if (input[28] < 0.283382) {
                var249 = 0.050373692;
            } else {
                var249 = -0.0074048354;
            }
        } else {
            var249 = -0.03711941;
        }
    } else {
        var249 = -0.040410567;
    }
    float var250;
    if (input[21] < -0.6813404) {
        if (input[60] < -0.5939551) {
            var250 = 0.04799984;
        } else {
            var250 = -0.024043411;
        }
    } else {
        if (input[22] < -0.40792823) {
            if (input[32] < 0.5269547) {
                var250 = -0.034582444;
            } else {
                if (input[44] < -1.2111927) {
                    var250 = 0.053898487;
                } else {
                    var250 = 0.013631431;
                }
            }
        } else {
            var250 = -0.040406656;
        }
    }
    float var251;
    if (input[8] < -0.61361164) {
        if (input[23] < -0.09205508) {
            var251 = -0.014585063;
        } else {
            if (input[56] < -0.2222347) {
                var251 = 0.05022989;
            } else {
                var251 = 0.01169066;
            }
        }
    } else {
        if (input[25] < 1.7048119) {
            var251 = -0.04021524;
        } else {
            var251 = 0.013312582;
        }
    }
    float var252;
    if (input[20] < -0.10668654) {
        if (input[23] < -0.3084773) {
            var252 = -0.03579328;
        } else {
            if (input[24] < -0.13095202) {
                var252 = 0.04950459;
            } else {
                var252 = 0.012584188;
            }
        }
    } else {
        if (input[58] < 1.5570321) {
            var252 = -0.039915934;
        } else {
            var252 = -0.011913475;
        }
    }
    float var253;
    if (input[30] < -0.25632364) {
        if (input[20] < -0.10668654) {
            if (input[23] < -0.06818463) {
                var253 = 0.0041274615;
            } else {
                var253 = 0.047680963;
            }
        } else {
            var253 = -0.025374057;
        }
    } else {
        var253 = -0.039811008;
    }
    float var254;
    if (input[20] < -0.24331747) {
        if (input[59] < -0.045688532) {
            if (input[14] < -0.19452882) {
                var254 = 0.0058615026;
            } else {
                var254 = 0.046434224;
            }
        } else {
            var254 = -0.03373632;
        }
    } else {
        if (input[0] < 1.1796927) {
            var254 = -0.039742745;
        } else {
            var254 = 0.0009982332;
        }
    }
    float var255;
    if (input[30] < -0.25632364) {
        if (input[20] < -0.10668654) {
            if (input[6] < -0.7142587) {
                var255 = 0.005539737;
            } else {
                var255 = 0.046421085;
            }
        } else {
            var255 = -0.025426228;
        }
    } else {
        var255 = -0.03946469;
    }
    float var256;
    if (input[20] < -0.10668654) {
        if (input[28] < 0.283382) {
            var256 = 0.043406572;
        } else {
            var256 = -0.026634805;
        }
    } else {
        var256 = -0.0394858;
    }
        float raw_scores[8] = {
        (float)(0.5 + (var1 + var2 + var3 + var4 + var5 + var6 + var7 + var8 + var9 + var10 + var11 + var12 + var13 + var14 + var15 + var16 + var17 + var18 + var19 + var20 + var21 + var22 + var23 + var24 + var25 + var26 + var27 + var28 + var29 + var30 + var31 + var32)),
        (float)(0.5 + (var33 + var34 + var35 + var36 + var37 + var38 + var39 + var40 + var41 + var42 + var43 + var44 + var45 + var46 + var47 + var48 + var49 + var50 + var51 + var52 + var53 + var54 + var55 + var56 + var57 + var58 + var59 + var60 + var61 + var62 + var63 + var64)),
        (float)(0.5 + (var65 + var66 + var67 + var68 + var69 + var70 + var71 + var72 + var73 + var74 + var75 + var76 + var77 + var78 + var79 + var80 + var81 + var82 + var83 + var84 + var85 + var86 + var87 + var88 + var89 + var90 + var91 + var92 + var93 + var94 + var95 + var96)),
        (float)(0.5 + (var97 + var98 + var99 + var100 + var101 + var102 + var103 + var104 + var105 + var106 + var107 + var108 + var109 + var110 + var111 + var112 + var113 + var114 + var115 + var116 + var117 + var118 + var119 + var120 + var121 + var122 + var123 + var124 + var125 + var126 + var127 + var128)),
        (float)(0.5 + (var129 + var130 + var131 + var132 + var133 + var134 + var135 + var136 + var137 + var138 + var139 + var140 + var141 + var142 + var143 + var144 + var145 + var146 + var147 + var148 + var149 + var150 + var151 + var152 + var153 + var154 + var155 + var156 + var157 + var158 + var159 + var160)),
        (float)(0.5 + (var161 + var162 + var163 + var164 + var165 + var166 + var167 + var168 + var169 + var170 + var171 + var172 + var173 + var174 + var175 + var176 + var177 + var178 + var179 + var180 + var181 + var182 + var183 + var184 + var185 + var186 + var187 + var188 + var189 + var190 + var191 + var192)),
        (float)(0.5 + (var193 + var194 + var195 + var196 + var197 + var198 + var199 + var200 + var201 + var202 + var203 + var204 + var205 + var206 + var207 + var208 + var209 + var210 + var211 + var212 + var213 + var214 + var215 + var216 + var217 + var218 + var219 + var220 + var221 + var222 + var223 + var224)),
        (float)(0.5 + (var225 + var226 + var227 + var228 + var229 + var230 + var231 + var232 + var233 + var234 + var235 + var236 + var237 + var238 + var239 + var240 + var241 + var242 + var243 + var244 + var245 + var246 + var247 + var248 + var249 + var250 + var251 + var252 + var253 + var254 + var255 + var256))
    };
    softmax(raw_scores, 8, var0);
    memcpy(output, var0, 8 * sizeof(float));
}

#ifdef __cplusplus
}
#endif
