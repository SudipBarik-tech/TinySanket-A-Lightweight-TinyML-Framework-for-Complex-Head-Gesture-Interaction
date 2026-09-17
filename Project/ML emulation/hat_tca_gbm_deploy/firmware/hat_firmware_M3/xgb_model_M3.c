// TCA-GBM Ablation Model M3 for ESP32-S3 (COMSNETS 2027)
// Hardware: Xtensa 32-bit LX7 single-precision hardware FPU
// Classes: 8 | Features: 65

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
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[18] < 2.026182) {
                if (input[20] < 1.0641359) {
                    var1 = 0.048142374;
                } else {
                    var1 = -0.03612739;
                }
            } else {
                var1 = -0.042232513;
            }
        } else {
            if (input[20] < 0.047007408) {
                var1 = 0.057638552;
            } else {
                var1 = 0.24504836;
            }
        }
    } else {
        var1 = -0.044995844;
    }
    float var2;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[18] < 2.026182) {
                if (input[20] < 1.0641359) {
                    var2 = 0.045220017;
                } else {
                    var2 = -0.03322326;
                }
            } else {
                var2 = -0.042096857;
            }
        } else {
            if (input[39] < 0.16515987) {
                var2 = 0.19798408;
            } else {
                var2 = 0.020469982;
            }
        }
    } else {
        var2 = -0.044637773;
    }
    float var3;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[39] < 2.4095566) {
                if (input[2] < 2.2805028) {
                    var3 = 0.01973332;
                } else {
                    var3 = -0.036380444;
                }
            } else {
                var3 = 0.11813277;
            }
        } else {
            if (input[39] < 0.16515987) {
                var3 = 0.18796518;
            } else {
                var3 = 0.060580414;
            }
        }
    } else {
        var3 = -0.04435972;
    }
    float var4;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[21] < 3.1937437) {
                if (input[2] < 2.2805028) {
                    var4 = 0.020328037;
                } else {
                    var4 = -0.040316038;
                }
            } else {
                if (input[20] < 0.0023506896) {
                    var4 = 0.028138487;
                } else {
                    var4 = 0.16045338;
                }
            }
        } else {
            if (input[20] < -0.011964217) {
                var4 = 0.041505132;
            } else {
                var4 = 0.14308998;
            }
        }
    } else {
        var4 = -0.044042077;
    }
    float var5;
    if (input[61] < 0.7094756) {
        var5 = -0.043639794;
    } else {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.5997391) {
                if (input[9] < 1.593914) {
                    var5 = -0.037904635;
                } else {
                    var5 = 0.075105794;
                }
            } else {
                if (input[2] < 2.2805028) {
                    var5 = 0.0775319;
                } else {
                    var5 = -0.008253608;
                }
            }
        } else {
            if (input[9] < -0.8423123) {
                var5 = -0.014170685;
            } else {
                var5 = -0.04204255;
            }
        }
    }
    float var6;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[1] < 2.5803332) {
                if (input[9] < -0.7904777) {
                    var6 = 0.045360394;
                } else {
                    var6 = -0.004882355;
                }
            } else {
                if (input[50] < 1.6536393) {
                    var6 = 0.13196556;
                } else {
                    var6 = -0.017081656;
                }
            }
        } else {
            if (input[39] < 0.21859789) {
                var6 = 0.12537119;
            } else {
                var6 = 0.042731274;
            }
        }
    } else {
        var6 = -0.043523263;
    }
    float var7;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[39] < 2.5431519) {
                if (input[18] < 2.026182) {
                    var7 = 0.02026491;
                } else {
                    var7 = -0.04180448;
                }
            } else {
                var7 = 0.10938278;
            }
        } else {
            if (input[39] < 0.16515987) {
                var7 = 0.11016346;
            } else {
                var7 = 0.023622055;
            }
        }
    } else {
        var7 = -0.043270443;
    }
    float var8;
    if (input[63] < 1.3080688) {
        if (input[20] < 1.0641359) {
            if (input[18] < 2.026182) {
                if (input[30] < 0.1132712) {
                    var8 = 0.024420952;
                } else {
                    var8 = 0.07968398;
                }
            } else {
                var8 = -0.041277155;
            }
        } else {
            if (input[20] < 1.4960337) {
                var8 = -0.011409114;
            } else {
                var8 = -0.04090734;
            }
        }
    } else {
        var8 = -0.04297941;
    }
    float var9;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[37] < 2.8055813) {
                if (input[18] < 2.026182) {
                    var9 = 0.012399342;
                } else {
                    var9 = -0.041027755;
                }
            } else {
                if (input[29] < -0.24392073) {
                    var9 = 0.014755862;
                } else {
                    var9 = 0.103085436;
                }
            }
        } else {
            if (input[39] < 0.16515987) {
                var9 = 0.0919806;
            } else {
                var9 = 0.013139695;
            }
        }
    } else {
        var9 = -0.042774327;
    }
    float var10;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[10] < 1.2304215) {
                if (input[18] < 2.026182) {
                    var10 = 0.026013784;
                } else {
                    var10 = -0.040096097;
                }
            } else {
                var10 = -0.03798914;
            }
        } else {
            if (input[27] < 1.6030349) {
                var10 = 0.015166261;
            } else {
                if (input[30] < 0.22699441) {
                    var10 = 0.021405386;
                } else {
                    var10 = 0.10351302;
                }
            }
        }
    } else {
        var10 = -0.042492006;
    }
    float var11;
    if (input[63] < 1.3080688) {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.5997391) {
                if (input[9] < 1.4643275) {
                    var11 = -0.03538791;
                } else {
                    var11 = 0.040251803;
                }
            } else {
                if (input[12] < 2.680046) {
                    var11 = 0.052158758;
                } else {
                    var11 = -0.031767912;
                }
            }
        } else {
            var11 = -0.04119779;
        }
    } else {
        var11 = -0.042324804;
    }
    float var12;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[9] < -0.22029705) {
                if (input[20] < 1.0641359) {
                    var12 = 0.041852046;
                } else {
                    var12 = -0.03506344;
                }
            } else {
                if (input[9] < 2.0085907) {
                    var12 = -0.026386483;
                } else {
                    var12 = 0.06547973;
                }
            }
        } else {
            if (input[20] < -0.18937404) {
                var12 = 0.0058264933;
            } else {
                if (input[9] < -1.1533198) {
                    var12 = 0.042269982;
                } else {
                    var12 = 0.088364616;
                }
            }
        }
    } else {
        var12 = -0.042087063;
    }
    float var13;
    if (input[61] < 0.7094756) {
        var13 = -0.041858826;
    } else {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.7048267) {
                if (input[9] < 1.516162) {
                    var13 = -0.039824117;
                } else {
                    var13 = 0.040185418;
                }
            } else {
                if (input[2] < 2.2805028) {
                    var13 = 0.048191953;
                } else {
                    var13 = -0.017679691;
                }
            }
        } else {
            if (input[9] < -0.8423123) {
                var13 = -0.013657097;
            } else {
                var13 = -0.040530987;
            }
        }
    }
    float var14;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[39] < 2.5431519) {
                if (input[20] < 0.5870672) {
                    var14 = 0.00951623;
                } else {
                    var14 = -0.029166622;
                }
            } else {
                if (input[20] < -0.050307453) {
                    var14 = 0.03549737;
                } else {
                    var14 = 0.08461677;
                }
            }
        } else {
            if (input[39] < 0.16515987) {
                var14 = 0.07300577;
            } else {
                var14 = 0.015709216;
            }
        }
    } else {
        var14 = -0.041641455;
    }
    float var15;
    if (input[61] < 0.7094756) {
        var15 = -0.041369494;
    } else {
        if (input[18] < 2.026182) {
            if (input[20] < 1.2303115) {
                if (input[2] < 2.2805028) {
                    var15 = 0.036135186;
                } else {
                    var15 = -0.01963726;
                }
            } else {
                if (input[20] < 1.4960337) {
                    var15 = -0.013435494;
                } else {
                    var15 = -0.039594736;
                }
            }
        } else {
            var15 = -0.040470302;
        }
    }
    float var16;
    if (input[63] < 1.3080688) {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[10] < 1.2553152) {
                    var16 = 0.037400812;
                } else {
                    var16 = -0.029852718;
                }
            } else {
                if (input[30] < 0.49261048) {
                    var16 = -0.03545864;
                } else {
                    var16 = 0.015095668;
                }
            }
        } else {
            var16 = -0.038376857;
        }
    } else {
        var16 = -0.041329417;
    }
    float var17;
    if (input[63] < 1.3080688) {
        if (input[11] < 2.9742484) {
            if (input[21] < 3.1937437) {
                if (input[24] < 2.744692) {
                    var17 = -0.0057712123;
                } else {
                    var17 = 0.04685735;
                }
            } else {
                if (input[20] < -0.050307453) {
                    var17 = -0.011944414;
                } else {
                    var17 = 0.103863046;
                }
            }
        } else {
            if (input[20] < 0.047007408) {
                var17 = 0.016095702;
            } else {
                var17 = 0.061444785;
            }
        }
    } else {
        var17 = -0.04111088;
    }
    float var18;
    if (input[61] < 0.7094756) {
        var18 = -0.04082911;
    } else {
        if (input[18] < 2.026182) {
            if (input[20] < 1.2303115) {
                if (input[30] < 0.043815233) {
                    var18 = 0.009689867;
                } else {
                    var18 = 0.048457637;
                }
            } else {
                if (input[19] < 0.70089006) {
                    var18 = -0.038241;
                } else {
                    var18 = -0.013323449;
                }
            }
        } else {
            var18 = -0.040214885;
        }
    }
    float var19;
    if (input[63] < 1.3080688) {
        if (input[10] < 1.2553152) {
            if (input[2] < 2.2805028) {
                if (input[19] < 1.0982478) {
                    var19 = 0.020007018;
                } else {
                    var19 = 0.07572153;
                }
            } else {
                if (input[10] < -0.8925638) {
                    var19 = 0.0023060988;
                } else {
                    var19 = -0.037767496;
                }
            }
        } else {
            var19 = -0.037433617;
        }
    } else {
        var19 = -0.040690325;
    }
    float var20;
    if (input[61] < 0.7094756) {
        var20 = -0.04039938;
    } else {
        if (input[18] < 2.026182) {
            if (input[20] < 1.0641359) {
                if (input[29] < 1.692691) {
                    var20 = 0.017477084;
                } else {
                    var20 = 0.08052973;
                }
            } else {
                if (input[20] < 1.4960337) {
                    var20 = -0.0073320325;
                } else {
                    var20 = -0.03856645;
                }
            }
        } else {
            var20 = -0.040206455;
        }
    }
    float var21;
    if (input[63] < 1.3080688) {
        if (input[20] < -0.29337084) {
            if (input[9] < 1.8012524) {
                if (input[20] < -0.7048267) {
                    var21 = -0.032384988;
                } else {
                    var21 = -0.0010339263;
                }
            } else {
                var21 = 0.036427483;
            }
        } else {
            if (input[12] < 2.680046) {
                if (input[2] < 2.2805028) {
                    var21 = 0.048880376;
                } else {
                    var21 = -0.023857994;
                }
            } else {
                var21 = -0.04233853;
            }
        }
    } else {
        var21 = -0.04040555;
    }
    float var22;
    if (input[63] < 1.3080688) {
        if (input[10] < 1.2553152) {
            if (input[12] < 2.680046) {
                if (input[2] < 2.2805028) {
                    var22 = 0.027738316;
                } else {
                    var22 = -0.021591648;
                }
            } else {
                if (input[10] < -0.7311251) {
                    var22 = -0.0015818866;
                } else {
                    var22 = -0.04090125;
                }
            }
        } else {
            var22 = -0.03528808;
        }
    } else {
        var22 = -0.040163577;
    }
    float var23;
    if (input[63] < 1.3080688) {
        if (input[18] < 2.026182) {
            if (input[21] < 3.1937437) {
                if (input[11] < 2.9742484) {
                    var23 = 0.0016221801;
                } else {
                    var23 = 0.0397873;
                }
            } else {
                if (input[20] < -0.050307453) {
                    var23 = 0.00067191897;
                } else {
                    var23 = 0.080289565;
                }
            }
        } else {
            var23 = -0.039467864;
        }
    } else {
        var23 = -0.040067077;
    }
    float var24;
    if (input[63] < 1.3080688) {
        if (input[10] < 1.2553152) {
            if (input[18] < 2.026182) {
                if (input[28] < 5.517119) {
                    var24 = 0.023877725;
                } else {
                    var24 = -0.04259149;
                }
            } else {
                var24 = -0.03855262;
            }
        } else {
            var24 = -0.037684087;
        }
    } else {
        var24 = -0.03975663;
    }
    float var25;
    if (input[61] < 0.7094756) {
        var25 = -0.039574485;
    } else {
        if (input[18] < 2.026182) {
            if (input[20] < 1.4960337) {
                if (input[29] < 1.6716409) {
                    var25 = 0.011627371;
                } else {
                    var25 = 0.053944662;
                }
            } else {
                var25 = -0.03731719;
            }
        } else {
            var25 = -0.039006997;
        }
    }
    float var26;
    if (input[63] < 1.3080688) {
        if (input[12] < 2.680046) {
            if (input[18] < 2.026182) {
                if (input[30] < -0.19721502) {
                    var26 = 0.0031124651;
                } else {
                    var26 = 0.034971263;
                }
            } else {
                var26 = -0.0385215;
            }
        } else {
            if (input[10] < -0.7311251) {
                var26 = -0.0057951515;
            } else {
                var26 = -0.040576857;
            }
        }
    } else {
        var26 = -0.039524946;
    }
    float var27;
    if (input[63] < 1.3080688) {
        if (input[2] < 2.2805028) {
            if (input[19] < 1.1777194) {
                if (input[24] < 2.744692) {
                    var27 = 0.0068495926;
                } else {
                    var27 = 0.06373959;
                }
            } else {
                if (input[19] < 2.3433022) {
                    var27 = 0.039005958;
                } else {
                    var27 = 0.09500226;
                }
            }
        } else {
            if (input[39] < 1.2339202) {
                var27 = -0.036142275;
            } else {
                var27 = 0.0115645155;
            }
        }
    } else {
        var27 = -0.039315816;
    }
    float var28;
    if (input[63] < 1.3080688) {
        if (input[12] < 2.680046) {
            if (input[10] < 1.2553152) {
                if (input[18] < 2.026182) {
                    var28 = 0.022379119;
                } else {
                    var28 = -0.03771854;
                }
            } else {
                var28 = -0.033149615;
            }
        } else {
            if (input[20] < -0.21986403) {
                var28 = -0.015150292;
            } else {
                var28 = -0.041370142;
            }
        }
    } else {
        var28 = -0.039167315;
    }
    float var29;
    if (input[63] < 1.3080688) {
        if (input[10] < 1.2553152) {
            if (input[18] < 2.026182) {
                if (input[28] < 5.517119) {
                    var29 = 0.021196019;
                } else {
                    var29 = -0.042727966;
                }
            } else {
                var29 = -0.037516918;
            }
        } else {
            var29 = -0.033883445;
        }
    } else {
        var29 = -0.039066695;
    }
    float var30;
    if (input[63] < 1.3080688) {
        if (input[30] < 1.3917234) {
            if (input[30] < -0.19721502) {
                if (input[40] < 0.3907288) {
                    var30 = 0.008856847;
                } else {
                    var30 = -0.035292964;
                }
            } else {
                if (input[20] < -0.7377159) {
                    var30 = -0.037361827;
                } else {
                    var30 = 0.031824272;
                }
            }
        } else {
            if (input[20] < 1.1732092) {
                var30 = -0.04459022;
            } else {
                var30 = -0.014980598;
            }
        }
    } else {
        var30 = -0.038911197;
    }
    float var31;
    if (input[18] < 2.026182) {
        if (input[12] < 2.680046) {
            if (input[29] < 1.6716409) {
                if (input[21] < 3.1937437) {
                    var31 = 0.0026253667;
                } else {
                    var31 = 0.040847294;
                }
            } else {
                if (input[19] < -0.78257895) {
                    var31 = 0.029804561;
                } else {
                    var31 = 0.0720522;
                }
            }
        } else {
            if (input[10] < -0.7672377) {
                var31 = -0.0034949782;
            } else {
                var31 = -0.04057805;
            }
        }
    } else {
        var31 = -0.039009262;
    }
    float var32;
    if (input[63] < 1.3080688) {
        if (input[30] < 1.3917234) {
            if (input[2] < 2.2805028) {
                if (input[30] < -0.19721502) {
                    var32 = 0.0003956025;
                } else {
                    var32 = 0.025603388;
                }
            } else {
                if (input[29] < 0.050781053) {
                    var32 = -0.03694183;
                } else {
                    var32 = 0.004276476;
                }
            }
        } else {
            var32 = -0.040784758;
        }
    } else {
        var32 = -0.03859617;
    }
    float var33;
    if (input[63] < 1.3080688) {
        if (input[10] < -0.37276223) {
            if (input[30] < 0.21999425) {
                if (input[30] < -0.57167685) {
                    var33 = 0.02004511;
                } else {
                    var33 = 0.17502499;
                }
            } else {
                if (input[30] < 0.85460407) {
                    var33 = 0.022491494;
                } else {
                    var33 = -0.038804084;
                }
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[10] < 0.21480265) {
                    var33 = 0.008438591;
                } else {
                    var33 = -0.036996458;
                }
            } else {
                var33 = 0.12290418;
            }
        }
    } else {
        var33 = -0.04496759;
    }
    float var34;
    if (input[50] < 0.15298073) {
        if (input[7] < 1.3351437) {
            if (input[19] < 2.1578686) {
                if (input[37] < 2.8055813) {
                    var34 = -0.041222394;
                } else {
                    var34 = 0.006169005;
                }
            } else {
                var34 = 0.04579153;
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[10] < 0.22784829) {
                    var34 = 0.034575563;
                } else {
                    var34 = -0.028504264;
                }
            } else {
                var34 = 0.119020425;
            }
        }
    } else {
        if (input[30] < 0.25521088) {
            if (input[30] < -0.5251042) {
                var34 = -0.024564773;
            } else {
                if (input[49] < 2.0275183) {
                    var34 = 0.16531858;
                } else {
                    var34 = 0.064536355;
                }
            }
        } else {
            if (input[50] < 1.5827706) {
                var34 = 0.034985915;
            } else {
                var34 = -0.034431517;
            }
        }
    }
    float var35;
    if (input[63] < 1.3080688) {
        if (input[10] < -0.37276223) {
            if (input[2] < 2.2805028) {
                if (input[20] < 0.07770637) {
                    var35 = 0.08151257;
                } else {
                    var35 = -0.011752511;
                }
            } else {
                if (input[29] < 0.050781053) {
                    var35 = 0.18950006;
                } else {
                    var35 = 0.07673152;
                }
            }
        } else {
            if (input[10] < 0.22784829) {
                if (input[30] < 0.46505234) {
                    var35 = 0.056205053;
                } else {
                    var35 = -0.029766025;
                }
            } else {
                if (input[19] < -1.0739746) {
                    var35 = -0.0012698886;
                } else {
                    var35 = -0.038765047;
                }
            }
        }
    } else {
        var35 = -0.044425573;
    }
    float var36;
    if (input[63] < 1.3080688) {
        if (input[10] < -0.17663904) {
            if (input[30] < 0.85460407) {
                if (input[20] < -0.53701335) {
                    var36 = -0.0043438375;
                } else {
                    var36 = 0.09711518;
                }
            } else {
                var36 = -0.040554717;
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[9] < 1.075568) {
                    var36 = -0.036318816;
                } else {
                    var36 = 0.020380821;
                }
            } else {
                var36 = 0.08137714;
            }
        }
    } else {
        var36 = -0.04411559;
    }
    float var37;
    if (input[63] < 1.3080688) {
        if (input[9] < -0.6090566) {
            if (input[2] < 2.2805028) {
                if (input[39] < 0.99344915) {
                    var37 = 0.061191376;
                } else {
                    var37 = -0.034719694;
                }
            } else {
                var37 = 0.13797158;
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[9] < 1.2829064) {
                    var37 = -0.01466116;
                } else {
                    var37 = 0.022499604;
                }
            } else {
                if (input[29] < -0.18077034) {
                    var37 = 0.052911766;
                } else {
                    var37 = 0.12258966;
                }
            }
        }
    } else {
        var37 = -0.043835077;
    }
    float var38;
    if (input[61] < 0.7094756) {
        var38 = -0.043450747;
    } else {
        if (input[20] < 0.8034087) {
            if (input[20] < -0.5512885) {
                if (input[30] < -0.34740615) {
                    var38 = 0.0009604573;
                } else {
                    var38 = -0.043406684;
                }
            } else {
                if (input[20] < 0.07770637) {
                    var38 = 0.093525015;
                } else {
                    var38 = 0.023599846;
                }
            }
        } else {
            var38 = -0.043192122;
        }
    }
    float var39;
    if (input[63] < 1.3080688) {
        if (input[30] < 0.31870264) {
            if (input[30] < -0.53752804) {
                if (input[9] < 1.2829064) {
                    var39 = -0.02691211;
                } else {
                    var39 = 0.038954206;
                }
            } else {
                if (input[20] < -0.5512885) {
                    var39 = -0.007238584;
                } else {
                    var39 = 0.09249695;
                }
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[9] < -0.6090566) {
                    var39 = -0.0058645904;
                } else {
                    var39 = -0.041985434;
                }
            } else {
                var39 = 0.05640516;
            }
        }
    } else {
        var39 = -0.043338504;
    }
    float var40;
    if (input[63] < 1.3080688) {
        if (input[10] < -0.17663904) {
            if (input[30] < 0.31870264) {
                if (input[30] < -0.57167685) {
                    var40 = 0.0043816427;
                } else {
                    var40 = 0.08124818;
                }
            } else {
                if (input[30] < 0.85460407) {
                    var40 = 0.016557492;
                } else {
                    var40 = -0.039922502;
                }
            }
        } else {
            if (input[13] < 2.4720662) {
                if (input[9] < 1.2829064) {
                    var40 = -0.03582563;
                } else {
                    var40 = 0.01421472;
                }
            } else {
                var40 = 0.06727808;
            }
        }
    } else {
        var40 = -0.04307841;
    }
    float var41;
    if (input[63] < 1.3080688) {
        if (input[20] < 0.8034087) {
            if (input[20] < -0.6495465) {
                if (input[9] < 1.2829064) {
                    var41 = -0.039401103;
                } else {
                    var41 = 0.019292975;
                }
            } else {
                if (input[39] < 0.9132921) {
                    var41 = 0.061936658;
                } else {
                    var41 = 0.004100385;
                }
            }
        } else {
            var41 = -0.041925635;
        }
    } else {
        var41 = -0.042797744;
    }
    float var42;
    if (input[63] < 1.3080688) {
        if (input[10] < -0.17663904) {
            if (input[2] < 2.2805028) {
                if (input[20] < 0.51954603) {
                    var42 = 0.037679106;
                } else {
                    var42 = -0.039562386;
                }
            } else {
                if (input[64] < 1.1494536) {
                    var42 = 0.03891364;
                } else {
                    var42 = 0.10728326;
                }
            }
        } else {
            if (input[12] < 2.680046) {
                if (input[19] < -0.88854104) {
                    var42 = 0.0051540616;
                } else {
                    var42 = -0.03161735;
                }
            } else {
                var42 = 0.048900988;
            }
        }
    } else {
        var42 = -0.04252814;
    }
    float var43;
    if (input[63] < 1.3080688) {
        if (input[10] < 0.06791448) {
            if (input[20] < 0.8034087) {
                if (input[20] < -0.6495465) {
                    var43 = -0.012589525;
                } else {
                    var43 = 0.052935533;
                }
            } else {
                var43 = -0.03921199;
            }
        } else {
            if (input[9] < 1.2829064) {
                if (input[62] < 1.2772722) {
                    var43 = -0.040396802;
                } else {
                    var43 = -0.005504229;
                }
            } else {
                if (input[9] < 1.8012524) {
                    var43 = 0.045287788;
                } else {
                    var43 = 0.0;
                }
            }
        }
    } else {
        var43 = -0.042286333;
    }
    float var44;
    if (input[61] < 0.7094756) {
        var44 = -0.04202393;
    } else {
        if (input[30] < 0.48907542) {
            if (input[30] < -0.61091) {
                if (input[9] < 1.3606583) {
                    var44 = -0.022182819;
                } else {
                    var44 = 0.03396506;
                }
            } else {
                if (input[18] < 2.026182) {
                    var44 = 0.059119813;
                } else {
                    var44 = -0.037068255;
                }
            }
        } else {
            if (input[9] < -0.6090566) {
                if (input[29] < 0.8506859) {
                    var44 = -0.028923182;
                } else {
                    var44 = 0.04989217;
                }
            } else {
                var44 = -0.041322272;
            }
        }
    }
    float var45;
    if (input[63] < 1.3080688) {
        if (input[30] < 0.29761204) {
            if (input[30] < -0.61091) {
                if (input[9] < 1.075568) {
                    var45 = -0.024059597;
                } else {
                    var45 = 0.027424065;
                }
            } else {
                if (input[30] < 0.06660075) {
                    var45 = 0.06206598;
                } else {
                    var45 = 0.010702658;
                }
            }
        } else {
            if (input[9] < -0.6090566) {
                if (input[19] < -0.5441643) {
                    var45 = 0.029834015;
                } else {
                    var45 = -0.029219465;
                }
            } else {
                if (input[39] < 1.0201682) {
                    var45 = -0.038374268;
                } else {
                    var45 = -0.0075469557;
                }
            }
        }
    } else {
        var45 = -0.04192978;
    }
    float var46;
    if (input[61] < 0.7094756) {
        var46 = -0.041601587;
    } else {
        if (input[30] < 0.31870264) {
            if (input[30] < -0.61091) {
                if (input[20] < 0.61415815) {
                    var46 = 0.0034194982;
                } else {
                    var46 = -0.039316766;
                }
            } else {
                if (input[20] < -0.7377159) {
                    var46 = -0.035573307;
                } else {
                    var46 = 0.05431567;
                }
            }
        } else {
            if (input[33] < 3.667644) {
                if (input[13] < 2.4720662) {
                    var46 = -0.032743096;
                } else {
                    var46 = 0.018059779;
                }
            } else {
                var46 = 0.040680476;
            }
        }
    }
    float var47;
    if (input[30] < 0.31870264) {
        if (input[10] < 0.22784829) {
            if (input[2] < 2.2805028) {
                if (input[7] < 1.3351437) {
                    var47 = -0.013389922;
                } else {
                    var47 = 0.039826475;
                }
            } else {
                if (input[64] < 1.1494536) {
                    var47 = 0.029309267;
                } else {
                    var47 = 0.08749317;
                }
            }
        } else {
            if (input[9] < 0.6090566) {
                var47 = -0.039113868;
            } else {
                if (input[9] < 1.7753351) {
                    var47 = 0.016860249;
                } else {
                    var47 = -0.015805623;
                }
            }
        }
    } else {
        if (input[9] < -0.6090566) {
            if (input[19] < -0.33224016) {
                if (input[39] < -0.28906333) {
                    var47 = 0.06732229;
                } else {
                    var47 = 0.0005052869;
                }
            } else {
                if (input[29] < 0.703335) {
                    var47 = -0.036361124;
                } else {
                    var47 = -0.006150197;
                }
            }
        } else {
            if (input[29] < 0.09288131) {
                var47 = -0.012898221;
            } else {
                var47 = -0.041233037;
            }
        }
    }
    float var48;
    if (input[63] < 1.3080688) {
        if (input[20] < 0.8034087) {
            if (input[20] < -0.6495465) {
                if (input[9] < 1.2310718) {
                    var48 = -0.03703599;
                } else {
                    var48 = 0.013107964;
                }
            } else {
                if (input[2] < 2.2805028) {
                    var48 = 0.02655919;
                } else {
                    var48 = 0.068694234;
                }
            }
        } else {
            var48 = -0.040587205;
        }
    } else {
        var48 = -0.0413747;
    }
    float var49;
    if (input[63] < 1.3080688) {
        if (input[20] < -0.5512885) {
            if (input[30] < -0.34740615) {
                if (input[9] < 0.816395) {
                    var49 = -0.025479151;
                } else {
                    var49 = 0.012235093;
                }
            } else {
                var49 = -0.043281592;
            }
        } else {
            if (input[20] < 0.51954603) {
                if (input[39] < 0.9132921) {
                    var49 = 0.048203085;
                } else {
                    var49 = -0.002485832;
                }
            } else {
                if (input[29] < 0.8506859) {
                    var49 = -0.04135619;
                } else {
                    var49 = 0.012094301;
                }
            }
        }
    } else {
        var49 = -0.041238897;
    }
    float var50;
    if (input[63] < 1.3080688) {
        if (input[20] < 0.8034087) {
            if (input[20] < -0.7048267) {
                if (input[9] < 1.2310718) {
                    var50 = -0.03939419;
                } else {
                    var50 = 0.01187574;
                }
            } else {
                if (input[2] < 2.2805028) {
                    var50 = 0.02199657;
                } else {
                    var50 = 0.06372723;
                }
            }
        } else {
            var50 = -0.039747696;
        }
    } else {
        var50 = -0.041010667;
    }
    float var51;
    if (input[61] < 0.7094756) {
        var51 = -0.04073397;
    } else {
        if (input[10] < 0.22784829) {
            if (input[18] < 2.026182) {
                if (input[2] < 2.2805028) {
                    var51 = 0.017026177;
                } else {
                    var51 = 0.05740941;
                }
            } else {
                var51 = -0.03907962;
            }
        } else {
            if (input[19] < -0.91503155) {
                if (input[10] < 1.1627265) {
                    var51 = 0.021937067;
                } else {
                    var51 = -0.034238454;
                }
            } else {
                var51 = -0.03656948;
            }
        }
    }
    float var52;
    if (input[63] < 1.3080688) {
        if (input[10] < 0.22784829) {
            if (input[30] < 0.48907542) {
                if (input[30] < -0.57167685) {
                    var52 = -0.0015146079;
                } else {
                    var52 = 0.038451195;
                }
            } else {
                if (input[19] < 0.0386271) {
                    var52 = -0.031477217;
                } else {
                    var52 = 0.0019220827;
                }
            }
        } else {
            if (input[19] < -0.91503155) {
                if (input[10] < 1.4941175) {
                    var52 = 0.014102589;
                } else {
                    var52 = -0.03434713;
                }
            } else {
                var52 = -0.037828796;
            }
        }
    } else {
        var52 = -0.040735524;
    }
    float var53;
    if (input[63] < 1.3080688) {
        if (input[10] < 0.17622668) {
            if (input[30] < 0.06660075) {
                if (input[30] < -0.61091) {
                    var53 = 0.002068521;
                } else {
                    var53 = 0.04352545;
                }
            } else {
                if (input[40] < 0.21537256) {
                    var53 = -0.02530942;
                } else {
                    var53 = 0.011868374;
                }
            }
        } else {
            if (input[19] < -0.91503155) {
                if (input[10] < 1.4941175) {
                    var53 = 0.015309199;
                } else {
                    var53 = -0.03397358;
                }
            } else {
                var53 = -0.034514952;
            }
        }
    } else {
        var53 = -0.04049589;
    }
    float var54;
    if (input[63] < 1.3080688) {
        if (input[10] < 0.17622668) {
            if (input[30] < 0.06300301) {
                if (input[30] < -0.61091) {
                    var54 = 0.00013255773;
                } else {
                    var54 = 0.042121854;
                }
            } else {
                if (input[20] < -0.37362167) {
                    var54 = -0.038009398;
                } else {
                    var54 = 0.008213747;
                }
            }
        } else {
            if (input[19] < -0.91503155) {
                if (input[10] < 1.1627265) {
                    var54 = 0.01859231;
                } else {
                    var54 = -0.03230047;
                }
            } else {
                var54 = -0.0359701;
            }
        }
    } else {
        var54 = -0.040296335;
    }
    float var55;
    if (input[61] < 0.7094756) {
        var55 = -0.04003271;
    } else {
        if (input[20] < 0.8034087) {
            if (input[18] < 2.026182) {
                if (input[40] < 0.88055336) {
                    var55 = 0.027823104;
                } else {
                    var55 = -0.0018215749;
                }
            } else {
                var55 = -0.039423663;
            }
        } else {
            var55 = -0.039425813;
        }
    }
    float var56;
    if (input[63] < 1.3080688) {
        if (input[10] < 0.22784829) {
            if (input[39] < 0.9132921) {
                if (input[40] < -0.23602451) {
                    var56 = 0.009744123;
                } else {
                    var56 = 0.04179403;
                }
            } else {
                if (input[32] < 4.113393) {
                    var56 = -0.02312624;
                } else {
                    var56 = 0.025668511;
                }
            }
        } else {
            if (input[19] < -0.91503155) {
                if (input[64] < 1.1494536) {
                    var56 = -0.021404224;
                } else {
                    var56 = 0.018221341;
                }
            } else {
                var56 = -0.035812892;
            }
        }
    } else {
        var56 = -0.040044807;
    }
    float var57;
    if (input[63] < 1.3080688) {
        if (input[30] < 0.7002754) {
            if (input[30] < -0.61091) {
                if (input[9] < 0.816395) {
                    var57 = -0.030043459;
                } else {
                    var57 = 0.01298215;
                }
            } else {
                if (input[20] < -0.7377159) {
                    var57 = -0.036634836;
                } else {
                    var57 = 0.030227846;
                }
            }
        } else {
            if (input[20] < 0.65230954) {
                var57 = -0.038370684;
            } else {
                var57 = -0.010787526;
            }
        }
    } else {
        var57 = -0.0397536;
    }
    float var58;
    if (input[18] < 2.026182) {
        if (input[20] < 0.07770637) {
            if (input[30] < -0.7278358) {
                if (input[9] < 0.816395) {
                    var58 = -0.037220508;
                } else {
                    var58 = 0.014466047;
                }
            } else {
                if (input[31] < 4.453898) {
                    var58 = 0.03606103;
                } else {
                    var58 = -0.013368587;
                }
            }
        } else {
            if (input[19] < 1.4426246) {
                if (input[19] < -0.33224016) {
                    var58 = 0.004669626;
                } else {
                    var58 = -0.038926594;
                }
            } else {
                if (input[9] < -0.71272576) {
                    var58 = 0.038673118;
                } else {
                    var58 = 0.0050724046;
                }
            }
        }
    } else {
        var58 = -0.040105555;
    }
    float var59;
    if (input[63] < 1.3080688) {
        if (input[20] < -0.7048267) {
            if (input[9] < 1.2310718) {
                var59 = -0.038457327;
            } else {
                if (input[10] < -0.13621014) {
                    var59 = -0.019413305;
                } else {
                    var59 = 0.012583082;
                }
            }
        } else {
            if (input[20] < 0.8034087) {
                if (input[2] < 2.2805028) {
                    var59 = 0.016045464;
                } else {
                    var59 = 0.05400792;
                }
            } else {
                var59 = -0.038898464;
            }
        }
    } else {
        var59 = -0.03952537;
    }
    float var60;
    if (input[30] < 0.13030808) {
        if (input[30] < -0.61091) {
            if (input[9] < 1.2310718) {
                if (input[19] < 1.257191) {
                    var60 = -0.03775592;
                } else {
                    var60 = 0.016686704;
                }
            } else {
                if (input[9] < 1.7753351) {
                    var60 = 0.053852193;
                } else {
                    var60 = -0.013040532;
                }
            }
        } else {
            if (input[20] < -0.6495465) {
                var60 = -0.035343822;
            } else {
                if (input[9] < 0.14254515) {
                    var60 = 0.020225255;
                } else {
                    var60 = 0.056641903;
                }
            }
        }
    } else {
        if (input[33] < 3.667644) {
            if (input[20] < -0.53701335) {
                var60 = -0.040521912;
            } else {
                if (input[19] < -0.33224016) {
                    var60 = -0.0018219477;
                } else {
                    var60 = -0.028183438;
                }
            }
        } else {
            var60 = 0.01226418;
        }
    }
    float var61;
    if (input[63] < 1.3080688) {
        if (input[20] < 0.8034087) {
            if (input[31] < 4.453898) {
                if (input[12] < 2.680046) {
                    var61 = 0.006562072;
                } else {
                    var61 = 0.0566234;
                }
            } else {
                if (input[19] < -0.5971453) {
                    var61 = -0.047894;
                } else {
                    var61 = -0.016933937;
                }
            }
        } else {
            var61 = -0.038393456;
        }
    } else {
        var61 = -0.039221387;
    }
    float var62;
    if (input[63] < 1.3080688) {
        if (input[30] < 0.7002754) {
            if (input[10] < 0.40981972) {
                if (input[2] < 2.2805028) {
                    var62 = 0.010258751;
                } else {
                    var62 = 0.04027656;
                }
            } else {
                if (input[0] < -0.823142) {
                    var62 = 0.00055302173;
                } else {
                    var62 = -0.03431466;
                }
            }
        } else {
            if (input[9] < -0.6090566) {
                var62 = -0.013569355;
            } else {
                var62 = -0.036808744;
            }
        }
    } else {
        var62 = -0.038955808;
    }
    float var63;
    if (input[63] < 1.3080688) {
        if (input[18] < 2.026182) {
            if (input[20] < 0.8034087) {
                if (input[39] < 0.9132921) {
                    var63 = 0.020424757;
                } else {
                    var63 = -0.013237829;
                }
            } else {
                var63 = -0.037135914;
            }
        } else {
            var63 = -0.03839467;
        }
    } else {
        var63 = -0.038840547;
    }
    float var64;
    if (input[63] < 1.3080688) {
        if (input[18] < 2.026182) {
            if (input[20] < 0.8034087) {
                if (input[32] < 4.113393) {
                    var64 = 0.009685371;
                } else {
                    var64 = 0.05518493;
                }
            } else {
                var64 = -0.037716456;
            }
        } else {
            var64 = -0.03833976;
        }
    } else {
        var64 = -0.038614847;
    }
    float var65;
    if (input[4] < 1.9806758) {
        if (input[61] < 0.7094756) {
            if (input[39] < 0.32547393) {
                if (input[24] < 2.744692) {
                    var65 = 0.0012241065;
                } else {
                    var65 = 0.14121494;
                }
            } else {
                if (input[30] < 0.072122686) {
                    var65 = -0.011731742;
                } else {
                    var65 = -0.042590555;
                }
            }
        } else {
            if (input[44] < 7.19068) {
                var65 = -0.043195985;
            } else {
                var65 = 0.037155557;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[40] < 0.6059411) {
                var65 = -0.03813039;
            } else {
                var65 = 0.037228756;
            }
        } else {
            if (input[40] < 0.015489534) {
                if (input[19] < 0.59492797) {
                    var65 = 0.04471401;
                } else {
                    var65 = 0.17592992;
                }
            } else {
                var65 = 0.25819406;
            }
        }
    }
    float var66;
    if (input[63] < 1.3080688) {
        if (input[44] < 7.19068) {
            if (input[24] < 2.744692) {
                if (input[3] < 2.4550867) {
                    var66 = -0.043760087;
                } else {
                    var66 = -0.0013370682;
                }
            } else {
                var66 = -0.00465143;
            }
        } else {
            var66 = 0.025298424;
        }
    } else {
        if (input[24] < 2.744692) {
            if (input[23] < 2.9472845) {
                if (input[30] < -1.0028999) {
                    var66 = 0.03963458;
                } else {
                    var66 = -0.041252136;
                }
            } else {
                if (input[19] < 0.09160814) {
                    var66 = 0.16923924;
                } else {
                    var66 = -0.014117647;
                }
            }
        } else {
            if (input[10] < -0.7672377) {
                var66 = -0.030019538;
            } else {
                if (input[10] < -0.18848728) {
                    var66 = 0.0972079;
                } else {
                    var66 = 0.21228975;
                }
            }
        }
    }
    float var67;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[28] < 5.517119) {
                var67 = -0.04415987;
            } else {
                var67 = 0.0059360336;
            }
        } else {
            if (input[10] < -0.11803403) {
                if (input[20] < -0.5997391) {
                    var67 = 0.058681067;
                } else {
                    var67 = -0.025896076;
                }
            } else {
                var67 = 0.12187811;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[63] < 1.3080688) {
                if (input[29] < 0.42968333) {
                    var67 = -0.041467573;
                } else {
                    var67 = -0.0019836237;
                }
            } else {
                if (input[19] < 0.40949434) {
                    var67 = 0.041664906;
                } else {
                    var67 = 0.10559471;
                }
            }
        } else {
            if (input[9] < -0.37580085) {
                var67 = 0.021396399;
            } else {
                var67 = 0.19061002;
            }
        }
    }
    float var68;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var68 = -0.04411878;
            } else {
                var68 = -0.012875142;
            }
        } else {
            if (input[10] < -0.11803403) {
                if (input[19] < -0.5176738) {
                    var68 = 0.05403539;
                } else {
                    var68 = -0.018240782;
                }
            } else {
                var68 = 0.1049084;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[30] < 0.25221485) {
                var68 = -0.03652778;
            } else {
                var68 = 0.0049194763;
            }
        } else {
            if (input[9] < -0.42763546) {
                var68 = 0.015566026;
            } else {
                if (input[30] < -0.165233) {
                    var68 = 0.06336946;
                } else {
                    var68 = 0.15462708;
                }
            }
        }
    }
    float var69;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var69 = -0.043881368;
            } else {
                var69 = -0.007811402;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[9] < -0.40171817) {
                    var69 = -0.022833638;
                } else {
                    var69 = 0.1201439;
                }
            } else {
                var69 = -0.037489258;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[40] < 0.8629941) {
                var69 = -0.036392845;
            } else {
                var69 = 0.014809091;
            }
        } else {
            if (input[9] < -0.42763546) {
                var69 = 0.016806973;
            } else {
                if (input[30] < -0.34740615) {
                    var69 = 0.040257253;
                } else {
                    var69 = 0.12999877;
                }
            }
        }
    }
    float var70;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var70 = -0.043614805;
            } else {
                var70 = 0.0018028865;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[20] < 1.0424912) {
                    var70 = 0.09200771;
                } else {
                    var70 = -0.038596828;
                }
            } else {
                var70 = -0.0366575;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[30] < 0.27946177) {
                var70 = -0.03970724;
            } else {
                var70 = 0.020623073;
            }
        } else {
            if (input[40] < 0.05759634) {
                if (input[19] < 0.70089006) {
                    var70 = 0.03595018;
                } else {
                    var70 = 0.12521228;
                }
            } else {
                var70 = 0.12074106;
            }
        }
    }
    float var71;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var71 = -0.043312702;
            } else {
                var71 = -0.006569294;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[9] < -0.50538737) {
                    var71 = -0.02467875;
                } else {
                    var71 = 0.09079935;
                }
            } else {
                var71 = -0.03353889;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[61] < 0.7094756) {
                if (input[19] < 0.4889659) {
                    var71 = 0.021200925;
                } else {
                    var71 = 0.09081143;
                }
            } else {
                if (input[39] < 0.32547393) {
                    var71 = -0.040080667;
                } else {
                    var71 = 0.0009247824;
                }
            }
        } else {
            if (input[9] < -0.42763546) {
                var71 = 0.025042282;
            } else {
                var71 = 0.11262033;
            }
        }
    }
    float var72;
    if (input[61] < 0.7094756) {
        if (input[4] < 1.9806758) {
            if (input[39] < 0.2720359) {
                if (input[24] < 2.744692) {
                    var72 = 0.00027629946;
                } else {
                    var72 = 0.08100693;
                }
            } else {
                if (input[19] < 0.8333427) {
                    var72 = -0.03978345;
                } else {
                    var72 = -0.009689581;
                }
            }
        } else {
            if (input[9] < -0.37580085) {
                var72 = 0.0006394594;
            } else {
                if (input[29] < -0.41232175) {
                    var72 = 0.030994656;
                } else {
                    var72 = 0.09748859;
                }
            }
        }
    } else {
        if (input[24] < 2.744692) {
            if (input[28] < 5.517119) {
                if (input[23] < 2.9472845) {
                    var72 = -0.041005097;
                } else {
                    var72 = -0.01272627;
                }
            } else {
                var72 = 0.0030351891;
            }
        } else {
            if (input[30] < 0.19709232) {
                var72 = -0.026037721;
            } else {
                var72 = 0.07934169;
            }
        }
    }
    float var73;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var73 = -0.04340329;
            } else {
                var73 = -0.0030512332;
            }
        } else {
            if (input[10] < -0.18848728) {
                if (input[20] < -0.2976621) {
                    var73 = 0.022544835;
                } else {
                    var73 = -0.029046455;
                }
            } else {
                if (input[20] < 0.6838959) {
                    var73 = 0.10731882;
                } else {
                    var73 = 0.0026206013;
                }
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[40] < 0.566292) {
                var73 = -0.03437048;
            } else {
                var73 = 0.016987488;
            }
        } else {
            if (input[9] < -0.29804894) {
                var73 = 0.015947329;
            } else {
                if (input[30] < -0.165233) {
                    var73 = 0.04779046;
                } else {
                    var73 = 0.09360246;
                }
            }
        }
    }
    float var74;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[14] < 2.6593368) {
                var74 = -0.04233195;
            } else {
                if (input[29] < 0.6401846) {
                    var74 = 0.007858882;
                } else {
                    var74 = -0.035002366;
                }
            }
        } else {
            if (input[39] < 0.2720359) {
                if (input[20] < 0.7736432) {
                    var74 = 0.06988719;
                } else {
                    var74 = -0.03365555;
                }
            } else {
                var74 = -0.0333207;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[63] < 1.3080688) {
                if (input[29] < 0.42968333) {
                    var74 = -0.03919826;
                } else {
                    var74 = -0.0013163707;
                }
            } else {
                if (input[19] < 0.51545644) {
                    var74 = 0.0054424223;
                } else {
                    var74 = 0.08798521;
                }
            }
        } else {
            if (input[10] < -0.81233025) {
                var74 = 0.008774077;
            } else {
                var74 = 0.08910964;
            }
        }
    }
    float var75;
    if (input[63] < 1.3080688) {
        if (input[9] < -1.2310718) {
            if (input[50] < 1.4173285) {
                var75 = -0.030497111;
            } else {
                var75 = 0.040718768;
            }
        } else {
            if (input[33] < 3.667644) {
                var75 = -0.03949813;
            } else {
                var75 = -0.015066294;
            }
        }
    } else {
        if (input[1] < 2.5803332) {
            if (input[20] < 0.7736432) {
                if (input[21] < 3.1937437) {
                    var75 = 0.05155289;
                } else {
                    var75 = -0.029127946;
                }
            } else {
                if (input[20] < 1.3081632) {
                    var75 = 0.0022792988;
                } else {
                    var75 = -0.036497414;
                }
            }
        } else {
            var75 = -0.03925097;
        }
    }
    float var76;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var76 = -0.042271618;
            } else {
                var76 = 0.013886793;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[20] < -0.5997391) {
                    var76 = 0.0778074;
                } else {
                    var76 = -0.002615341;
                }
            } else {
                var76 = -0.0330108;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[30] < 0.25221485) {
                var76 = -0.035356168;
            } else {
                var76 = 0.0010072947;
            }
        } else {
            if (input[9] < -0.29804894) {
                if (input[39] < -0.18218727) {
                    var76 = -0.012060978;
                } else {
                    var76 = 0.032756917;
                }
            } else {
                if (input[30] < -0.17628136) {
                    var76 = 0.04151857;
                } else {
                    var76 = 0.077915676;
                }
            }
        }
    }
    float var77;
    if (input[63] < 1.3080688) {
        if (input[33] < 3.667644) {
            if (input[43] < 6.4549727) {
                if (input[3] < 2.4550867) {
                    var77 = -0.04104667;
                } else {
                    var77 = -0.00080009503;
                }
            } else {
                var77 = 0.0040487433;
            }
        } else {
            var77 = 0.0036413877;
        }
    } else {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[10] < -0.11803403) {
                    var77 = 0.021121055;
                } else {
                    var77 = 0.068165;
                }
            } else {
                var77 = -0.0377559;
            }
        } else {
            var77 = -0.03846244;
        }
    }
    float var78;
    if (input[63] < 1.3080688) {
        if (input[33] < 3.667644) {
            if (input[43] < 6.4549727) {
                if (input[3] < 2.4550867) {
                    var78 = -0.0412338;
                } else {
                    var78 = 0.004274164;
                }
            } else {
                var78 = 0.0077171326;
            }
        } else {
            var78 = 0.010875763;
        }
    } else {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[20] < 1.3081632) {
                    var78 = 0.042377524;
                } else {
                    var78 = -0.035678435;
                }
            } else {
                var78 = -0.037572265;
            }
        } else {
            var78 = -0.038277227;
        }
    }
    float var79;
    if (input[63] < 1.3080688) {
        if (input[24] < 2.744692) {
            if (input[33] < 3.667644) {
                var79 = -0.039058167;
            } else {
                var79 = -0.01414798;
            }
        } else {
            var79 = 0.00034894954;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[20] < 1.3081632) {
                if (input[10] < -0.9694506) {
                    var79 = -0.003805729;
                } else {
                    var79 = 0.036719933;
                }
            } else {
                var79 = -0.036364157;
            }
        } else {
            var79 = -0.03725834;
        }
    }
    float var80;
    if (input[63] < 1.3080688) {
        if (input[9] < -1.2310718) {
            if (input[20] < 0.032087836) {
                var80 = -0.034582652;
            } else {
                var80 = 0.0469778;
            }
        } else {
            if (input[24] < 2.744692) {
                var80 = -0.037378207;
            } else {
                var80 = -0.0059889667;
            }
        }
    } else {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[10] < -0.19348598) {
                    var80 = 0.012800263;
                } else {
                    var80 = 0.055325273;
                }
            } else {
                var80 = -0.03712218;
            }
        } else {
            var80 = -0.037803207;
        }
    }
    float var81;
    if (input[4] < 1.9806758) {
        if (input[24] < 2.744692) {
            if (input[14] < 2.6593368) {
                var81 = -0.04048268;
            } else {
                if (input[29] < -0.47547212) {
                    var81 = 0.061080344;
                } else {
                    var81 = -0.03651857;
                }
            }
        } else {
            if (input[39] < 0.32547393) {
                var81 = 0.05112446;
            } else {
                var81 = -0.033265676;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[63] < 1.3080688) {
                if (input[29] < -0.05446958) {
                    var81 = -0.03604966;
                } else {
                    var81 = -0.00079748634;
                }
            } else {
                if (input[10] < -0.6400077) {
                    var81 = 0.04927842;
                } else {
                    var81 = 0.021825664;
                }
            }
        } else {
            if (input[40] < 0.15490161) {
                var81 = 0.017754314;
            } else {
                var81 = 0.06468205;
            }
        }
    }
    float var82;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[28] < 5.517119) {
                var82 = -0.040533494;
            } else {
                var82 = 0.010658674;
            }
        } else {
            if (input[30] < -0.9914897) {
                var82 = 0.063587956;
            } else {
                if (input[39] < 0.32547393) {
                    var82 = 0.013955868;
                } else {
                    var82 = -0.039634943;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[61] < 0.7094756) {
                if (input[19] < 0.6214185) {
                    var82 = 0.003161266;
                } else {
                    var82 = 0.07394355;
                }
            } else {
                if (input[10] < -0.14409588) {
                    var82 = -0.03805677;
                } else {
                    var82 = -0.0017625692;
                }
            }
        } else {
            if (input[40] < 0.3432906) {
                var82 = 0.007925551;
            } else {
                var82 = 0.06437001;
            }
        }
    }
    float var83;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[49] < 2.1077044) {
                var83 = -0.040516634;
            } else {
                if (input[29] < -0.15972021) {
                    var83 = 0.0031799572;
                } else {
                    var83 = -0.034153827;
                }
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[20] < 1.0424912) {
                    var83 = 0.039734345;
                } else {
                    var83 = -0.034744192;
                }
            } else {
                var83 = -0.0344691;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[63] < 1.3080688) {
                if (input[10] < -0.22261979) {
                    var83 = -0.036118805;
                } else {
                    var83 = -0.00032265802;
                }
            } else {
                if (input[9] < 0.0129586505) {
                    var83 = 0.003333604;
                } else {
                    var83 = 0.039313965;
                }
            }
        } else {
            if (input[9] < -0.42763546) {
                var83 = 0.003055843;
            } else {
                if (input[29] < -0.033419453) {
                    var83 = 0.02433049;
                } else {
                    var83 = 0.064969055;
                }
            }
        }
    }
    float var84;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[30] < 0.6639342) {
                    var84 = 0.023084156;
                } else {
                    var84 = 0.0588274;
                }
            } else {
                var84 = -0.035214495;
            }
        } else {
            var84 = -0.03594335;
        }
    } else {
        if (input[44] < 7.19068) {
            if (input[43] < 6.4549727) {
                if (input[23] < 2.9472845) {
                    var84 = -0.03702715;
                } else {
                    var84 = -0.010244867;
                }
            } else {
                var84 = 0.023953522;
            }
        } else {
            var84 = 0.04891183;
        }
    }
    float var85;
    if (input[4] < 1.9806758) {
        if (input[24] < 2.744692) {
            if (input[14] < 2.6593368) {
                if (input[0] < -0.823142) {
                    var85 = -0.020097964;
                } else {
                    var85 = -0.03993446;
                }
            } else {
                if (input[30] < -0.98558766) {
                    var85 = 0.059978098;
                } else {
                    var85 = -0.028106673;
                }
            }
        } else {
            if (input[39] < 0.32547393) {
                if (input[9] < 0.86822957) {
                    var85 = 0.06267384;
                } else {
                    var85 = -0.0069507686;
                }
            } else {
                var85 = -0.032372303;
            }
        }
    } else {
        if (input[9] < -0.71272576) {
            var85 = -0.032518253;
        } else {
            if (input[62] < 1.2772722) {
                if (input[63] < 1.3080688) {
                    var85 = -0.02874904;
                } else {
                    var85 = 0.026428336;
                }
            } else {
                var85 = 0.057288516;
            }
        }
    }
    float var86;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var86 = -0.04058741;
            } else {
                var86 = 0.01594858;
            }
        } else {
            if (input[39] < 0.2720359) {
                if (input[27] < 1.6030349) {
                    var86 = 0.035509888;
                } else {
                    var86 = -0.019394537;
                }
            } else {
                if (input[29] < 0.36653295) {
                    var86 = -0.009485919;
                } else {
                    var86 = -0.035710175;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[63] < 1.3080688) {
                var86 = -0.027258806;
            } else {
                if (input[10] < -0.53404707) {
                    var86 = 0.04552876;
                } else {
                    var86 = 0.0039375345;
                }
            }
        } else {
            if (input[10] < -0.7979256) {
                var86 = 0.0013396358;
            } else {
                var86 = 0.056151252;
            }
        }
    }
    float var87;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var87 = -0.040339172;
            } else {
                var87 = 0.011525139;
            }
        } else {
            if (input[30] < -0.9914897) {
                var87 = 0.05769347;
            } else {
                if (input[39] < 0.43234998) {
                    var87 = 0.016603766;
                } else {
                    var87 = -0.038231086;
                }
            }
        }
    } else {
        if (input[10] < -0.8905544) {
            var87 = -0.019392151;
        } else {
            if (input[40] < 0.05759634) {
                if (input[19] < 0.70089006) {
                    var87 = -0.0017007899;
                } else {
                    var87 = 0.04352229;
                }
            } else {
                if (input[29] < 0.3244327) {
                    var87 = 0.017622603;
                } else {
                    var87 = 0.060990434;
                }
            }
        }
    }
    float var88;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[10] < -0.16500358) {
                    var88 = 0.016458238;
                } else {
                    var88 = 0.043698806;
                }
            } else {
                var88 = -0.03368349;
            }
        } else {
            var88 = -0.033988565;
        }
    } else {
        if (input[44] < 7.19068) {
            if (input[24] < 2.744692) {
                if (input[3] < 2.4550867) {
                    var88 = -0.03767214;
                } else {
                    var88 = -0.016904064;
                }
            } else {
                var88 = 0.017907917;
            }
        } else {
            var88 = 0.036761597;
        }
    }
    float var89;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[4] < 1.9806758) {
                if (input[39] < 0.32547393) {
                    var89 = 0.024779757;
                } else {
                    var89 = -0.026148183;
                }
            } else {
                if (input[39] < 0.40563098) {
                    var89 = 0.013048033;
                } else {
                    var89 = 0.047464788;
                }
            }
        } else {
            var89 = -0.034200385;
        }
    } else {
        if (input[24] < 2.744692) {
            if (input[49] < 2.3081696) {
                var89 = -0.037347358;
            } else {
                var89 = 0.01208415;
            }
        } else {
            var89 = 0.017893346;
        }
    }
    float var90;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[14] < 2.6593368) {
                if (input[9] < -1.1792371) {
                    var90 = -0.015960343;
                } else {
                    var90 = -0.040812936;
                }
            } else {
                var90 = -0.006647998;
            }
        } else {
            if (input[19] < -0.38522118) {
                if (input[29] < 0.82963574) {
                    var90 = 0.056479543;
                } else {
                    var90 = 0.019604169;
                }
            } else {
                if (input[10] < -0.15160352) {
                    var90 = -0.017769378;
                } else {
                    var90 = 0.031242672;
                }
            }
        }
    } else {
        if (input[9] < -0.29804894) {
            if (input[40] < 0.8629941) {
                var90 = -0.027392536;
            } else {
                var90 = 0.024594601;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[19] < 0.4889659) {
                    var90 = -0.0038338073;
                } else {
                    var90 = 0.0513278;
                }
            } else {
                if (input[29] < 0.34548283) {
                    var90 = 0.023827394;
                } else {
                    var90 = 0.05638428;
                }
            }
        }
    }
    float var91;
    if (input[63] < 1.3080688) {
        if (input[50] < 1.7063096) {
            if (input[19] < -0.88854104) {
                if (input[10] < -0.32955387) {
                    var91 = 0.0140475985;
                } else {
                    var91 = -0.033172064;
                }
            } else {
                var91 = -0.035383854;
            }
        } else {
            if (input[29] < -0.28602096) {
                var91 = 0.036881436;
            } else {
                var91 = -0.02003485;
            }
        }
    } else {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[10] < -0.28561905) {
                    var91 = 0.007573298;
                } else {
                    var91 = 0.03580327;
                }
            } else {
                var91 = -0.03310252;
            }
        } else {
            var91 = -0.03321387;
        }
    }
    float var92;
    if (input[27] < 1.6030349) {
        if (input[2] < 2.2805028) {
            if (input[1] < 2.5803332) {
                if (input[9] < 1.1274025) {
                    var92 = 0.024534017;
                } else {
                    var92 = -0.014801677;
                }
            } else {
                var92 = -0.036398966;
            }
        } else {
            var92 = -0.037303694;
        }
    } else {
        var92 = -0.03770396;
    }
    float var93;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var93 = -0.039523292;
            } else {
                var93 = 0.021723006;
            }
        } else {
            if (input[29] < -0.47547212) {
                if (input[9] < -0.37580085) {
                    var93 = 0.016256059;
                } else {
                    var93 = 0.065677576;
                }
            } else {
                if (input[39] < 0.32547393) {
                    var93 = 0.00940051;
                } else {
                    var93 = -0.037383012;
                }
            }
        }
    } else {
        if (input[29] < -0.39127162) {
            if (input[19] < 0.70089006) {
                var93 = -0.033344883;
            } else {
                var93 = 0.019926677;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[20] < -1.0563513) {
                    var93 = 0.029632555;
                } else {
                    var93 = -0.0045219003;
                }
            } else {
                if (input[9] < -0.40171817) {
                    var93 = 0.01248315;
                } else {
                    var93 = 0.051114116;
                }
            }
        }
    }
    float var94;
    if (input[4] < 1.9806758) {
        if (input[63] < 1.3080688) {
            if (input[33] < 3.667644) {
                if (input[0] < -0.20595774) {
                    var94 = -0.017554095;
                } else {
                    var94 = -0.04006564;
                }
            } else {
                var94 = 0.014301472;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[19] < -0.014353935) {
                    var94 = 0.031939276;
                } else {
                    var94 = -0.010256193;
                }
            } else {
                var94 = -0.029429486;
            }
        }
    } else {
        if (input[40] < 0.5064605) {
            if (input[9] < -0.29804894) {
                var94 = -0.023723925;
            } else {
                if (input[19] < 0.70089006) {
                    var94 = 0.0065978244;
                } else {
                    var94 = 0.048004698;
                }
            }
        } else {
            if (input[19] < 1.0452667) {
                var94 = 0.05393919;
            } else {
                var94 = 0.012605075;
            }
        }
    }
    float var95;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[2] < 2.2805028) {
                if (input[49] < 0.4237961) {
                    var95 = 0.026109109;
                } else {
                    var95 = -0.0090431655;
                }
            } else {
                var95 = -0.031195842;
            }
        } else {
            var95 = -0.03168394;
        }
    } else {
        if (input[44] < 7.19068) {
            if (input[4] < 1.9806758) {
                var95 = -0.03789076;
            } else {
                if (input[39] < 0.08500283) {
                    var95 = -0.015467275;
                } else {
                    var95 = 0.019821044;
                }
            }
        } else {
            var95 = 0.04150262;
        }
    }
    float var96;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[33] < 3.667644) {
                var96 = -0.03912327;
            } else {
                var96 = 0.00783814;
            }
        } else {
            if (input[29] < -0.47547212) {
                if (input[20] < 0.60632944) {
                    var96 = 0.05526891;
                } else {
                    var96 = 0.0067959325;
                }
            } else {
                if (input[20] < -1.032473) {
                    var96 = 0.013724897;
                } else {
                    var96 = -0.03170451;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[10] < 0.18580729) {
                if (input[30] < -0.0147883715) {
                    var96 = -0.03324697;
                } else {
                    var96 = 0.009452355;
                }
            } else {
                var96 = 0.029210059;
            }
        } else {
            if (input[10] < -0.51333773) {
                var96 = 0.0069554946;
            } else {
                var96 = 0.050703324;
            }
        }
    }
    float var97;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[9] < -1.3088237) {
                var97 = -0.000032803535;
            } else {
                if (input[34] < 3.6998007) {
                    var97 = -0.044836912;
                } else {
                    var97 = -0.017248226;
                }
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.40563098) {
                    var97 = 0.15712485;
                } else {
                    var97 = -0.01885477;
                }
            } else {
                if (input[19] < -0.5441643) {
                    var97 = -0.0089221485;
                } else {
                    var97 = -0.040266536;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[9] < -0.37580085) {
                var97 = -0.04135442;
            } else {
                var97 = 0.07581736;
            }
        } else {
            var97 = 0.24011573;
        }
    }
    float var98;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[34] < 3.6998007) {
                if (input[10] < -1.1727779) {
                    var98 = -0.010156567;
                } else {
                    var98 = -0.044974998;
                }
            } else {
                var98 = 0.0009169785;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.40563098) {
                    var98 = 0.12073297;
                } else {
                    var98 = -0.013760019;
                }
            } else {
                if (input[19] < -0.35873067) {
                    var98 = -0.0057938676;
                } else {
                    var98 = -0.03977109;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[20] < 0.15732086) {
                var98 = 0.06299798;
            } else {
                var98 = -0.037678145;
            }
        } else {
            var98 = 0.18830206;
        }
    }
    float var99;
    if (input[61] < 0.7094756) {
        if (input[30] < 0.6639342) {
            if (input[20] < 0.38223836) {
                if (input[19] < -0.38522118) {
                    var99 = 0.03574666;
                } else {
                    var99 = 0.15153107;
                }
            } else {
                if (input[9] < 0.038875952) {
                    var99 = -0.03919466;
                } else {
                    var99 = 0.025165167;
                }
            }
        } else {
            var99 = -0.04261145;
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var99 = -0.043592565;
            } else {
                if (input[30] < 0.09905746) {
                    var99 = 0.048328903;
                } else {
                    var99 = -0.03967415;
                }
            }
        } else {
            if (input[20] < -0.050307453) {
                var99 = 0.07482747;
            } else {
                var99 = -0.03509462;
            }
        }
    }
    float var100;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.16500358) {
            if (input[19] < -0.7295979) {
                if (input[40] < 0.26467344) {
                    var100 = 0.08036741;
                } else {
                    var100 = -0.024169156;
                }
            } else {
                if (input[19] < 0.7803616) {
                    var100 = 0.1412101;
                } else {
                    var100 = 0.05033991;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var100 = -0.03809435;
            } else {
                if (input[20] < 0.27691445) {
                    var100 = 0.03955335;
                } else {
                    var100 = -0.036261573;
                }
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[34] < 3.6998007) {
                if (input[33] < 3.667644) {
                    var100 = -0.04419325;
                } else {
                    var100 = -0.020865919;
                }
            } else {
                var100 = -0.017186064;
            }
        } else {
            if (input[29] < -0.454422) {
                var100 = -0.035508487;
            } else {
                var100 = 0.08292925;
            }
        }
    }
    float var101;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.16500358) {
            if (input[10] < -0.47965655) {
                if (input[29] < 0.57703424) {
                    var101 = 0.13361196;
                } else {
                    var101 = 0.082326695;
                }
            } else {
                if (input[19] < -0.38522118) {
                    var101 = 0.0013262945;
                } else {
                    var101 = 0.07698967;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var101 = -0.038876593;
            } else {
                if (input[30] < 0.6286199) {
                    var101 = 0.050249234;
                } else {
                    var101 = -0.034770757;
                }
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[33] < 3.667644) {
                if (input[34] < 3.6998007) {
                    var101 = -0.043635853;
                } else {
                    var101 = -0.020017918;
                }
            } else {
                if (input[30] < -0.10746436) {
                    var101 = 0.029760763;
                } else {
                    var101 = -0.03635541;
                }
            }
        } else {
            var101 = 0.015117064;
        }
    }
    float var102;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[9] < -0.9459815) {
                if (input[20] < -0.28186756) {
                    var102 = 0.025251195;
                } else {
                    var102 = -0.040265225;
                }
            } else {
                var102 = -0.044070356;
            }
        } else {
            if (input[20] < 0.3319264) {
                if (input[40] < 0.15490161) {
                    var102 = 0.071040116;
                } else {
                    var102 = -0.01083458;
                }
            } else {
                var102 = -0.03722885;
            }
        }
    } else {
        if (input[9] < -0.45355275) {
            if (input[20] < 0.3054404) {
                var102 = 0.008242052;
            } else {
                var102 = -0.03946939;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[9] < 0.40171817) {
                    var102 = 0.012741452;
                } else {
                    var102 = 0.06391638;
                }
            } else {
                var102 = 0.13018216;
            }
        }
    }
    float var103;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[9] < -0.9459815) {
                if (input[20] < -0.28186756) {
                    var103 = 0.022615774;
                } else {
                    var103 = -0.039682105;
                }
            } else {
                var103 = -0.043848213;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.37891194) {
                    var103 = 0.07057032;
                } else {
                    var103 = -0.015549489;
                }
            } else {
                if (input[39] < -0.2089063) {
                    var103 = -0.039543394;
                } else {
                    var103 = -0.014557431;
                }
            }
        }
    } else {
        if (input[9] < -0.50538737) {
            var103 = -0.031815782;
        } else {
            if (input[10] < -0.19989035) {
                if (input[39] < 0.43234998) {
                    var103 = 0.070200056;
                } else {
                    var103 = 0.12609509;
                }
            } else {
                var103 = -0.008987258;
            }
        }
    }
    float var104;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.15160352) {
            if (input[30] < 0.6088914) {
                if (input[60] < 2.4983847) {
                    var104 = 0.081720285;
                } else {
                    var104 = 0.013379345;
                }
            } else {
                var104 = 0.0001847731;
            }
        } else {
            if (input[10] < 0.18580729) {
                if (input[30] < 0.15473782) {
                    var104 = 0.040118914;
                } else {
                    var104 = -0.029170914;
                }
            } else {
                var104 = -0.036595434;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[3] < 2.4550867) {
                if (input[34] < 3.6998007) {
                    var104 = -0.043012448;
                } else {
                    var104 = -0.013937852;
                }
            } else {
                if (input[9] < -0.6349739) {
                    var104 = -0.036925867;
                } else {
                    var104 = 0.03491066;
                }
            }
        } else {
            var104 = 0.03227973;
        }
    }
    float var105;
    if (input[3] < 2.4550867) {
        if (input[61] < 0.7094756) {
            if (input[10] < -0.18848728) {
                if (input[13] < 2.4720662) {
                    var105 = 0.013889564;
                } else {
                    var105 = 0.09149304;
                }
            } else {
                if (input[20] < 0.14766693) {
                    var105 = -0.0020877926;
                } else {
                    var105 = -0.03875923;
                }
            }
        } else {
            if (input[34] < 3.6998007) {
                if (input[63] < 1.3080688) {
                    var105 = -0.043393355;
                } else {
                    var105 = -0.011224832;
                }
            } else {
                var105 = 0.002575953;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[20] < 0.15732086) {
                if (input[30] < 0.05086213) {
                    var105 = 0.05325176;
                } else {
                    var105 = 0.0022638214;
                }
            } else {
                var105 = -0.028937375;
            }
        } else {
            var105 = 0.097172976;
        }
    }
    float var106;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.15160352) {
            if (input[19] < -0.38522118) {
                if (input[10] < -0.83323395) {
                    var106 = 0.06489918;
                } else {
                    var106 = -0.003977836;
                }
            } else {
                if (input[20] < 0.40830454) {
                    var106 = 0.07822323;
                } else {
                    var106 = 0.008262932;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var106 = -0.036935676;
            } else {
                if (input[20] < 0.31362838) {
                    var106 = 0.038913436;
                } else {
                    var106 = -0.034096263;
                }
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[3] < 2.4550867) {
                var106 = -0.042538933;
            } else {
                if (input[9] < -0.58313924) {
                    var106 = -0.03679191;
                } else {
                    var106 = 0.041670293;
                }
            }
        } else {
            if (input[29] < -0.47547212) {
                var106 = -0.036076616;
            } else {
                var106 = 0.07006444;
            }
        }
    }
    float var107;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.16500358) {
            if (input[10] < -0.3862305) {
                if (input[9] < 0.11662785) {
                    var107 = 0.0826786;
                } else {
                    var107 = 0.049115513;
                }
            } else {
                if (input[30] < -0.21080439) {
                    var107 = 0.05421857;
                } else {
                    var107 = -0.0043283696;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var107 = -0.035257995;
            } else {
                if (input[29] < -0.41232175) {
                    var107 = 0.030074205;
                } else {
                    var107 = -0.02011265;
                }
            }
        }
    } else {
        if (input[3] < 2.4550867) {
            if (input[23] < 2.9472845) {
                if (input[59] < 2.9790742) {
                    var107 = -0.042022754;
                } else {
                    var107 = -0.013816587;
                }
            } else {
                var107 = -0.005890072;
            }
        } else {
            if (input[9] < -0.45355275) {
                var107 = -0.035771668;
            } else {
                var107 = 0.06368771;
            }
        }
    }
    float var108;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.12546782) {
            if (input[3] < 2.4550867) {
                if (input[9] < -0.19437976) {
                    var108 = 0.07791972;
                } else {
                    var108 = 0.0070498884;
                }
            } else {
                if (input[9] < -0.40171817) {
                    var108 = 0.022407863;
                } else {
                    var108 = 0.0783987;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var108 = -0.03553339;
            } else {
                if (input[24] < 2.744692) {
                    var108 = 0.027973894;
                } else {
                    var108 = -0.024822708;
                }
            }
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var108 = -0.0419347;
            } else {
                if (input[30] < 0.5242681) {
                    var108 = 0.025172908;
                } else {
                    var108 = -0.035100523;
                }
            }
        } else {
            if (input[10] < -0.7311251) {
                var108 = 0.06720196;
            } else {
                var108 = -0.019375473;
            }
        }
    }
    float var109;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.12546782) {
            if (input[19] < 1.2836814) {
                if (input[19] < -0.38522118) {
                    var109 = 0.023235908;
                } else {
                    var109 = 0.06585016;
                }
            } else {
                var109 = -0.00615882;
            }
        } else {
            if (input[10] < 0.18580729) {
                if (input[30] < 0.15473782) {
                    var109 = 0.044698197;
                } else {
                    var109 = -0.027145151;
                }
            } else {
                var109 = -0.032742515;
            }
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var109 = -0.042021804;
            } else {
                if (input[30] < 0.5242681) {
                    var109 = 0.027822431;
                } else {
                    var109 = -0.035182677;
                }
            }
        } else {
            if (input[10] < -0.7311251) {
                var109 = 0.0663947;
            } else {
                var109 = -0.017890329;
            }
        }
    }
    float var110;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.3862305) {
            if (input[20] < 0.3319264) {
                if (input[19] < 1.0982478) {
                    var110 = 0.063495986;
                } else {
                    var110 = 0.017992198;
                }
            } else {
                var110 = 0.015676856;
            }
        } else {
            if (input[40] < -0.5789347) {
                if (input[10] < 0.085480824) {
                    var110 = 0.027294401;
                } else {
                    var110 = -0.024833968;
                }
            } else {
                var110 = -0.039699264;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[33] < 3.667644) {
                if (input[34] < 3.6998007) {
                    var110 = -0.041604042;
                } else {
                    var110 = -0.009078232;
                }
            } else {
                var110 = 0.002717469;
            }
        } else {
            var110 = 0.03134309;
        }
    }
    float var111;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[34] < 3.6998007) {
                if (input[24] < 2.744692) {
                    var111 = -0.04197581;
                } else {
                    var111 = -0.013913996;
                }
            } else {
                var111 = 0.008401293;
            }
        } else {
            if (input[20] < 0.38223836) {
                if (input[30] < 0.6286199) {
                    var111 = 0.041095596;
                } else {
                    var111 = -0.035140477;
                }
            } else {
                var111 = -0.037610017;
            }
        }
    } else {
        if (input[9] < -0.50538737) {
            if (input[19] < 0.1710797) {
                var111 = -0.0133224195;
            } else {
                var111 = -0.04118873;
            }
        } else {
            if (input[10] < -0.19989035) {
                if (input[39] < 0.43234998) {
                    var111 = 0.044166774;
                } else {
                    var111 = 0.077403374;
                }
            } else {
                var111 = -0.0069650672;
            }
        }
    }
    float var112;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.015533148) {
            if (input[30] < 0.6639342) {
                if (input[19] < -0.04084445) {
                    var112 = 0.023441758;
                } else {
                    var112 = 0.05849239;
                }
            } else {
                var112 = -0.03481052;
            }
        } else {
            if (input[20] < 0.14766693) {
                var112 = -0.005369378;
            } else {
                var112 = -0.03996575;
            }
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var112 = -0.04106028;
            } else {
                if (input[10] < -0.3518491) {
                    var112 = 0.023216233;
                } else {
                    var112 = -0.03470939;
                }
            }
        } else {
            if (input[20] < -0.20752928) {
                var112 = 0.08001485;
            } else {
                var112 = -0.033167575;
            }
        }
    }
    float var113;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.085614964) {
            if (input[30] < 0.6088914) {
                if (input[20] < 0.38223836) {
                    var113 = 0.048894122;
                } else {
                    var113 = -0.0063543376;
                }
            } else {
                var113 = -0.00799109;
            }
        } else {
            if (input[10] < 0.18580729) {
                if (input[30] < 0.15473782) {
                    var113 = 0.028892139;
                } else {
                    var113 = -0.02393932;
                }
            } else {
                var113 = -0.03617997;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[39] < 1.8484575) {
                var113 = -0.04088967;
            } else {
                var113 = -0.0026923663;
            }
        } else {
            if (input[29] < -0.47547212) {
                var113 = -0.0342253;
            } else {
                var113 = 0.035634764;
            }
        }
    }
    float var114;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.015533148) {
            if (input[30] < 0.6639342) {
                if (input[29] < 0.57703424) {
                    var114 = 0.055479363;
                } else {
                    var114 = 0.023297327;
                }
            } else {
                var114 = -0.034334492;
            }
        } else {
            if (input[4] < 1.9806758) {
                var114 = -0.03675579;
            } else {
                var114 = 0.004731711;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[33] < 3.667644) {
                if (input[10] < -1.0277655) {
                    var114 = -0.016444324;
                } else {
                    var114 = -0.041292973;
                }
            } else {
                var114 = 0.00018276375;
            }
        } else {
            if (input[29] < 0.008680801) {
                var114 = -0.015033775;
            } else {
                var114 = 0.06037799;
            }
        }
    }
    float var115;
    if (input[61] < 0.7094756) {
        if (input[10] < 0.085480824) {
            if (input[19] < -0.49118325) {
                if (input[20] < -1.0665296) {
                    var115 = 0.052900422;
                } else {
                    var115 = -0.011956902;
                }
            } else {
                if (input[19] < 0.7803616) {
                    var115 = 0.051701143;
                } else {
                    var115 = 0.012487485;
                }
            }
        } else {
            if (input[29] < 0.6191345) {
                var115 = -0.03944908;
            } else {
                var115 = 0.0011420894;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[33] < 3.667644) {
                if (input[10] < -1.0277655) {
                    var115 = -0.014129181;
                } else {
                    var115 = -0.04112061;
                }
            } else {
                var115 = 0.0030237506;
            }
        } else {
            if (input[29] < -0.13867009) {
                var115 = -0.014148366;
            } else {
                var115 = 0.06571569;
            }
        }
    }
    float var116;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.16500358) {
            if (input[19] < -0.49118325) {
                if (input[20] < -1.0621644) {
                    var116 = 0.048544127;
                } else {
                    var116 = -0.011714965;
                }
            } else {
                if (input[19] < 1.1777194) {
                    var116 = 0.05160591;
                } else {
                    var116 = -0.0017628465;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var116 = -0.033697817;
            } else {
                if (input[62] < 1.2772722) {
                    var116 = 0.019448554;
                } else {
                    var116 = -0.014870324;
                }
            }
        }
    } else {
        if (input[3] < 2.4550867) {
            if (input[63] < 1.3080688) {
                var116 = -0.038370326;
            } else {
                var116 = -0.010805705;
            }
        } else {
            if (input[39] < 0.539226) {
                var116 = -0.03121374;
            } else {
                var116 = 0.05766529;
            }
        }
    }
    float var117;
    if (input[61] < 0.7094756) {
        if (input[10] < 0.085480824) {
            if (input[19] < -0.49118325) {
                if (input[10] < -0.8925638) {
                    var117 = 0.045750227;
                } else {
                    var117 = -0.006703982;
                }
            } else {
                if (input[19] < 0.7273806) {
                    var117 = 0.049130395;
                } else {
                    var117 = 0.010298922;
                }
            }
        } else {
            if (input[29] < 0.5559841) {
                var117 = -0.038389906;
            } else {
                var117 = -0.006999344;
            }
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var117 = -0.040234625;
            } else {
                if (input[20] < 0.15732086) {
                    var117 = 0.032401763;
                } else {
                    var117 = -0.03254989;
                }
            }
        } else {
            var117 = 0.032574225;
        }
    }
    float var118;
    if (input[63] < 1.3080688) {
        if (input[34] < 3.6998007) {
            if (input[24] < 2.744692) {
                var118 = -0.03665641;
            } else {
                var118 = -0.0017287588;
            }
        } else {
            var118 = 0.018998666;
        }
    } else {
        if (input[20] < 0.5744899) {
            if (input[3] < 2.4550867) {
                if (input[40] < 0.15490161) {
                    var118 = 0.028245687;
                } else {
                    var118 = -0.03221223;
                }
            } else {
                if (input[20] < -0.102213696) {
                    var118 = 0.03133682;
                } else {
                    var118 = 0.057216566;
                }
            }
        } else {
            var118 = -0.03749956;
        }
    }
    float var119;
    if (input[61] < 0.7094756) {
        if (input[10] < -0.4063436) {
            if (input[19] < 1.0717573) {
                if (input[10] < -0.7696275) {
                    var119 = 0.047990575;
                } else {
                    var119 = 0.025629895;
                }
            } else {
                var119 = -0.008047991;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[3] < 2.4550867) {
                    var119 = -0.03949367;
                } else {
                    var119 = 0.0042920704;
                }
            } else {
                if (input[0] < 0.4112265) {
                    var119 = 0.031398725;
                } else {
                    var119 = -0.033086766;
                }
            }
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var119 = -0.03887148;
            } else {
                if (input[39] < 0.16515987) {
                    var119 = -0.032006364;
                } else {
                    var119 = 0.018317856;
                }
            }
        } else {
            var119 = 0.033945788;
        }
    }
    float var120;
    if (input[3] < 2.4550867) {
        if (input[13] < 2.4720662) {
            if (input[23] < 2.9472845) {
                if (input[0] < -0.823142) {
                    var120 = -0.017620055;
                } else {
                    var120 = -0.040039588;
                }
            } else {
                if (input[40] < 0.05759634) {
                    var120 = 0.031614237;
                } else {
                    var120 = -0.025499867;
                }
            }
        } else {
            if (input[30] < 0.6088914) {
                if (input[9] < 0.06479325) {
                    var120 = 0.04934332;
                } else {
                    var120 = -0.02732455;
                }
            } else {
                var120 = -0.034421433;
            }
        }
    } else {
        if (input[9] < -0.50538737) {
            var120 = -0.027912745;
        } else {
            if (input[39] < 0.43234998) {
                if (input[9] < 0.6349739) {
                    var120 = -0.0006097286;
                } else {
                    var120 = 0.043129496;
                }
            } else {
                var120 = 0.06066163;
            }
        }
    }
    float var121;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[30] < 0.6639342) {
                if (input[10] < -0.3862305) {
                    var121 = 0.033771783;
                } else {
                    var121 = 0.008181384;
                }
            } else {
                var121 = -0.02805525;
            }
        } else {
            var121 = -0.03791415;
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[33] < 3.667644) {
                if (input[4] < 1.9806758) {
                    var121 = -0.04043506;
                } else {
                    var121 = -0.017718844;
                }
            } else {
                var121 = -0.0024055406;
            }
        } else {
            var121 = 0.031208277;
        }
    }
    float var122;
    if (input[63] < 1.3080688) {
        if (input[34] < 3.6998007) {
            if (input[10] < -1.0431631) {
                var122 = -0.014298198;
            } else {
                var122 = -0.039131403;
            }
        } else {
            var122 = 0.02732956;
        }
    } else {
        if (input[20] < 0.38223836) {
            if (input[30] < 0.6639342) {
                if (input[9] < 0.0129586505) {
                    var122 = 0.04979558;
                } else {
                    var122 = 0.012094826;
                }
            } else {
                var122 = -0.03112856;
            }
        } else {
            if (input[9] < 0.06479325) {
                var122 = -0.04146694;
            } else {
                var122 = 0.011644506;
            }
        }
    }
    float var123;
    if (input[61] < 0.7094756) {
        if (input[30] < 0.6639342) {
            if (input[20] < 0.5744899) {
                if (input[20] < -0.44185638) {
                    var123 = 0.012543665;
                } else {
                    var123 = 0.03911999;
                }
            } else {
                var123 = -0.034201454;
            }
        } else {
            var123 = -0.035292026;
        }
    } else {
        if (input[3] < 2.4550867) {
            if (input[60] < 2.4638684) {
                if (input[23] < 2.9472845) {
                    var123 = -0.040021814;
                } else {
                    var123 = -0.005942792;
                }
            } else {
                var123 = 0.009702016;
            }
        } else {
            if (input[20] < 0.15732086) {
                var123 = 0.046487782;
            } else {
                var123 = -0.01960011;
            }
        }
    }
    float var124;
    if (input[61] < 0.7094756) {
        if (input[20] < 0.38223836) {
            if (input[1] < 2.5803332) {
                if (input[20] < -0.44185638) {
                    var124 = 0.013399791;
                } else {
                    var124 = 0.041360002;
                }
            } else {
                var124 = -0.03508017;
            }
        } else {
            if (input[9] < -0.038875952) {
                var124 = -0.041215878;
            } else {
                var124 = -0.005501073;
            }
        }
    } else {
        if (input[23] < 2.9472845) {
            if (input[33] < 3.667644) {
                var124 = -0.03956288;
            } else {
                var124 = -0.000102956124;
            }
        } else {
            var124 = 0.013816301;
        }
    }
    float var125;
    if (input[3] < 2.4550867) {
        if (input[4] < 1.9806758) {
            if (input[34] < 3.6998007) {
                if (input[9] < -1.2051545) {
                    var125 = -0.011767494;
                } else {
                    var125 = -0.040255174;
                }
            } else {
                var125 = 0.016398296;
            }
        } else {
            if (input[39] < 0.539226) {
                if (input[19] < 0.70089006) {
                    var125 = 0.03385454;
                } else {
                    var125 = -0.013839006;
                }
            } else {
                if (input[19] < 0.6214185) {
                    var125 = -0.037443195;
                } else {
                    var125 = 0.0043689576;
                }
            }
        }
    } else {
        if (input[9] < -0.45355275) {
            if (input[39] < -0.36922035) {
                var125 = -0.03599797;
            } else {
                var125 = -0.004352703;
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[19] < -0.38522118) {
                    var125 = -0.020708667;
                } else {
                    var125 = 0.03879469;
                }
            } else {
                var125 = 0.05365023;
            }
        }
    }
    float var126;
    if (input[61] < 0.7094756) {
        if (input[20] < 0.38223836) {
            if (input[30] < 0.6639342) {
                if (input[19] < -0.38522118) {
                    var126 = 0.0024459995;
                } else {
                    var126 = 0.032062806;
                }
            } else {
                var126 = -0.028596276;
            }
        } else {
            var126 = -0.026996266;
        }
    } else {
        if (input[10] < -0.50897783) {
            if (input[63] < 1.3080688) {
                if (input[20] < -0.28186756) {
                    var126 = -0.0009234754;
                } else {
                    var126 = -0.037413396;
                }
            } else {
                var126 = 0.04389137;
            }
        } else {
            var126 = -0.039289918;
        }
    }
    float var127;
    if (input[61] < 0.7094756) {
        if (input[1] < 2.5803332) {
            if (input[10] < 0.18580729) {
                if (input[20] < 0.40830454) {
                    var127 = 0.029738147;
                } else {
                    var127 = -0.0048291716;
                }
            } else {
                var127 = -0.023795523;
            }
        } else {
            var127 = -0.03645268;
        }
    } else {
        if (input[34] < 3.6998007) {
            if (input[63] < 1.3080688) {
                var127 = -0.03967051;
            } else {
                var127 = 0.0020362015;
            }
        } else {
            var127 = 0.026848175;
        }
    }
    float var128;
    if (input[61] < 0.7094756) {
        if (input[30] < 0.6639342) {
            if (input[1] < 2.5803332) {
                if (input[20] < 0.5744899) {
                    var128 = 0.026340146;
                } else {
                    var128 = -0.026377885;
                }
            } else {
                var128 = -0.033026207;
            }
        } else {
            var128 = -0.0329501;
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[34] < 3.6998007) {
                var128 = -0.039023116;
            } else {
                var128 = 0.020404773;
            }
        } else {
            if (input[30] < 0.22699441) {
                var128 = 0.033345025;
            } else {
                var128 = -0.011992529;
            }
        }
    }
    float var129;
    if (input[62] < 1.2772722) {
        if (input[4] < 1.9806758) {
            if (input[14] < 2.6593368) {
                if (input[0] < -0.823142) {
                    var129 = 0.067216516;
                } else {
                    var129 = -0.028145412;
                }
            } else {
                if (input[40] < -0.18505788) {
                    var129 = 0.20998083;
                } else {
                    var129 = 0.014909363;
                }
            }
        } else {
            if (input[61] < 0.7094756) {
                var129 = -0.030298168;
            } else {
                if (input[37] < 2.8055813) {
                    var129 = 0.2471281;
                } else {
                    var129 = -0.011938288;
                }
            }
        }
    } else {
        if (input[37] < 2.8055813) {
            if (input[14] < 2.6593368) {
                var129 = -0.044225067;
            } else {
                if (input[10] < -0.29089513) {
                    var129 = -0.041707672;
                } else {
                    var129 = 0.054310367;
                }
            }
        } else {
            var129 = 0.060075913;
        }
    }
    float var130;
    if (input[20] < 1.5471656) {
        if (input[30] < -1.0039823) {
            if (input[20] < -0.25342685) {
                if (input[9] < 1.334741) {
                    var130 = 0.1709043;
                } else {
                    var130 = -0.027545787;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var130 = -0.033282686;
                } else {
                    var130 = 0.055216253;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[30] < 2.0403001) {
                    var130 = -0.042232126;
                } else {
                    var130 = -0.0035815842;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var130 = -0.043169484;
                } else {
                    var130 = 0.1893957;
                }
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[19] < 0.51545644) {
                var130 = 0.23085451;
            } else {
                var130 = 0.1164853;
            }
        } else {
            var130 = -0.009803378;
        }
    }
    float var131;
    if (input[62] < 1.2772722) {
        if (input[4] < 1.9806758) {
            if (input[30] < 2.20816) {
                if (input[10] < 2.0173435) {
                    var131 = -0.014285153;
                } else {
                    var131 = 0.11179369;
                }
            } else {
                var131 = 0.15545842;
            }
        } else {
            if (input[61] < 0.7094756) {
                var131 = -0.031434737;
            } else {
                if (input[40] < -0.043530963) {
                    var131 = 0.17568147;
                } else {
                    var131 = 0.025144765;
                }
            }
        }
    } else {
        if (input[37] < 2.8055813) {
            if (input[30] < 1.9972032) {
                var131 = -0.042497106;
            } else {
                var131 = 0.020783888;
            }
        } else {
            var131 = 0.03760946;
        }
    }
    float var132;
    if (input[20] < 1.5471656) {
        if (input[30] < -1.0039823) {
            if (input[63] < 1.3080688) {
                if (input[2] < 2.2805028) {
                    var132 = 0.07635471;
                } else {
                    var132 = -0.027390305;
                }
            } else {
                var132 = -0.041127108;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[20] < 1.148775) {
                    var132 = -0.040432353;
                } else {
                    var132 = -0.010197356;
                }
            } else {
                if (input[19] < -0.75608844) {
                    var132 = 0.1007905;
                } else {
                    var132 = -0.019138016;
                }
            }
        }
    } else {
        if (input[12] < 2.680046) {
            var132 = 0.15381771;
        } else {
            var132 = -0.010012967;
        }
    }
    float var133;
    if (input[20] < 1.4960337) {
        if (input[30] < -1.0039823) {
            if (input[63] < 1.3080688) {
                if (input[9] < 1.334741) {
                    var133 = 0.09601113;
                } else {
                    var133 = -0.029233072;
                }
            } else {
                var133 = -0.040946756;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[30] < -0.46584964) {
                    var133 = -0.014353227;
                } else {
                    var133 = -0.041292436;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var133 = -0.036360044;
                } else {
                    var133 = 0.14044635;
                }
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[10] < 0.8380102) {
                var133 = 0.15212858;
            } else {
                var133 = 0.065691754;
            }
        } else {
            var133 = -0.016737605;
        }
    }
    float var134;
    if (input[20] < 1.5471656) {
        if (input[19] < -0.9680126) {
            if (input[9] < 1.516162) {
                if (input[62] < 1.2772722) {
                    var134 = 0.07847889;
                } else {
                    var134 = -0.02849401;
                }
            } else {
                if (input[10] < 0.034257717) {
                    var134 = -0.008836341;
                } else {
                    var134 = -0.036917143;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[7] < 1.3351437) {
                    var134 = -0.042958602;
                } else {
                    var134 = -0.019640736;
                }
            } else {
                if (input[63] < 1.3080688) {
                    var134 = 0.06827056;
                } else {
                    var134 = -0.03545921;
                }
            }
        }
    } else {
        if (input[9] < -0.37580085) {
            var134 = 0.12026594;
        } else {
            var134 = -0.012021529;
        }
    }
    float var135;
    if (input[20] < 1.4960337) {
        if (input[30] < -0.9726981) {
            if (input[63] < 1.3080688) {
                if (input[9] < 1.2569891) {
                    var135 = 0.07711475;
                } else {
                    var135 = -0.018601345;
                }
            } else {
                var135 = -0.040527463;
            }
        } else {
            if (input[27] < 1.6030349) {
                if (input[19] < 2.2638307) {
                    var135 = -0.042905442;
                } else {
                    var135 = -0.01470666;
                }
            } else {
                if (input[20] < -0.7048267) {
                    var135 = 0.05060748;
                } else {
                    var135 = -0.035270233;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[20] < 1.7735871) {
                var135 = 0.0658507;
            } else {
                var135 = 0.12079726;
            }
        } else {
            var135 = 0.0014018042;
        }
    }
    float var136;
    if (input[20] < 1.5471656) {
        if (input[4] < 1.9806758) {
            if (input[0] < -0.823142) {
                if (input[9] < 1.334741) {
                    var136 = 0.088065304;
                } else {
                    var136 = -0.020684643;
                }
            } else {
                if (input[10] < 1.9461155) {
                    var136 = -0.038419507;
                } else {
                    var136 = 0.032526933;
                }
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[9] < -0.73864305) {
                    var136 = -0.0069640675;
                } else {
                    var136 = 0.077101745;
                }
            } else {
                var136 = -0.035820846;
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[9] < -0.40171817) {
                var136 = 0.1072651;
            } else {
                var136 = 0.046846945;
            }
        } else {
            var136 = -0.012364803;
        }
    }
    float var137;
    if (input[62] < 1.2772722) {
        if (input[2] < 2.2805028) {
            if (input[1] < 2.5803332) {
                if (input[9] < 1.2569891) {
                    var137 = 0.06015613;
                } else {
                    var137 = -0.0046857023;
                }
            } else {
                var137 = -0.04087668;
            }
        } else {
            var137 = -0.040630784;
        }
    } else {
        if (input[14] < 2.6593368) {
            if (input[19] < -0.94152206) {
                var137 = -0.013726514;
            } else {
                var137 = -0.04216986;
            }
        } else {
            if (input[9] < -0.50538737) {
                var137 = 0.06491536;
            } else {
                var137 = -0.03894496;
            }
        }
    }
    float var138;
    if (input[20] < 1.4960337) {
        if (input[30] < -1.0039823) {
            if (input[61] < 0.7094756) {
                var138 = -0.033347063;
            } else {
                if (input[9] < 1.2569891) {
                    var138 = 0.074805476;
                } else {
                    var138 = -0.014205854;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[7] < 1.3351437) {
                    var138 = -0.042899646;
                } else {
                    var138 = -0.030446252;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var138 = -0.039081376;
                } else {
                    var138 = 0.098619364;
                }
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[19] < 0.9922857) {
                if (input[9] < -0.45355275) {
                    var138 = 0.09998428;
                } else {
                    var138 = 0.04800919;
                }
            } else {
                var138 = 0.018849727;
            }
        } else {
            var138 = -0.015182407;
        }
    }
    float var139;
    if (input[62] < 1.2772722) {
        if (input[2] < 2.2805028) {
            if (input[1] < 2.5803332) {
                if (input[9] < 1.516162) {
                    var139 = 0.0501372;
                } else {
                    var139 = -0.021352412;
                }
            } else {
                var139 = -0.040530436;
            }
        } else {
            var139 = -0.040031094;
        }
    } else {
        if (input[30] < -0.44438437) {
            var139 = 0.034488287;
        } else {
            if (input[9] < -0.55722195) {
                if (input[10] < -0.25899324) {
                    var139 = -0.033309504;
                } else {
                    var139 = 0.02127214;
                }
            } else {
                var139 = -0.04247199;
            }
        }
    }
    float var140;
    if (input[62] < 1.2772722) {
        if (input[2] < 2.2805028) {
            if (input[1] < 2.5803332) {
                if (input[61] < 0.7094756) {
                    var140 = -0.017415622;
                } else {
                    var140 = 0.05043376;
                }
            } else {
                var140 = -0.039955232;
            }
        } else {
            var140 = -0.039683692;
        }
    } else {
        if (input[9] < -0.50538737) {
            if (input[14] < 2.6593368) {
                if (input[10] < -0.6748532) {
                    var140 = -0.03763272;
                } else {
                    var140 = -0.01575045;
                }
            } else {
                var140 = 0.056774557;
            }
        } else {
            var140 = -0.042296518;
        }
    }
    float var141;
    if (input[20] < 1.4960337) {
        if (input[61] < 0.7094756) {
            if (input[19] < -1.0209936) {
                var141 = -0.013316257;
            } else {
                var141 = -0.04243141;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[20] < -1.0572747) {
                    var141 = 0.030784123;
                } else {
                    var141 = -0.0286911;
                }
            } else {
                if (input[37] < 2.8055813) {
                    var141 = 0.07824223;
                } else {
                    var141 = -0.023415916;
                }
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[19] < 0.9657952) {
                if (input[10] < 0.8380102) {
                    var141 = 0.085433036;
                } else {
                    var141 = 0.051675357;
                }
            } else {
                var141 = 0.021474125;
            }
        } else {
            var141 = -0.014657647;
        }
    }
    float var142;
    if (input[20] < 1.5471656) {
        if (input[30] < -0.9726981) {
            if (input[20] < -0.015790831) {
                if (input[10] < 1.604869) {
                    var142 = 0.02837898;
                } else {
                    var142 = 0.07785975;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var142 = -0.04071386;
                } else {
                    var142 = 0.036892977;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[20] < 1.148775) {
                    var142 = -0.04130756;
                } else {
                    var142 = -0.004953704;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var142 = -0.03626927;
                } else {
                    var142 = 0.0787221;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            var142 = 0.071272664;
        } else {
            var142 = 0.018932544;
        }
    }
    float var143;
    if (input[20] < 1.4960337) {
        if (input[20] < -0.31451192) {
            if (input[63] < 1.3080688) {
                if (input[4] < 1.9806758) {
                    var143 = 0.008281872;
                } else {
                    var143 = 0.07433963;
                }
            } else {
                if (input[30] < 0.85776263) {
                    var143 = -0.04014138;
                } else {
                    var143 = 0.017610501;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[10] < 1.032828) {
                    var143 = -0.039403457;
                } else {
                    var143 = -0.01223743;
                }
            } else {
                if (input[30] < -0.2634749) {
                    var143 = 0.025301857;
                } else {
                    var143 = -0.040086903;
                }
            }
        }
    } else {
        if (input[3] < 2.4550867) {
            if (input[4] < 1.9806758) {
                var143 = -0.017826997;
            } else {
                var143 = 0.07168334;
            }
        } else {
            var143 = 0.07755966;
        }
    }
    float var144;
    if (input[40] < -0.043530963) {
        if (input[2] < 2.2805028) {
            if (input[62] < 1.2772722) {
                if (input[1] < 2.5803332) {
                    var144 = 0.039184015;
                } else {
                    var144 = -0.036104523;
                }
            } else {
                if (input[14] < 2.6593368) {
                    var144 = -0.033876136;
                } else {
                    var144 = 0.015240117;
                }
            }
        } else {
            var144 = -0.040917575;
        }
    } else {
        if (input[29] < -0.49652225) {
            if (input[40] < 1.275984) {
                var144 = -0.037710413;
            } else {
                if (input[50] < 0.2666023) {
                    var144 = 0.08198794;
                } else {
                    var144 = -0.006702732;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                var144 = -0.04178977;
            } else {
                if (input[39] < 0.19187887) {
                    var144 = 0.021959664;
                } else {
                    var144 = -0.031905755;
                }
            }
        }
    }
    float var145;
    if (input[20] < 1.4960337) {
        if (input[30] < -1.0039823) {
            if (input[9] < 1.516162) {
                if (input[19] < 0.1710797) {
                    var145 = 0.06414734;
                } else {
                    var145 = -0.011927891;
                }
            } else {
                var145 = -0.03930197;
            }
        } else {
            if (input[27] < 1.6030349) {
                if (input[19] < 1.6015676) {
                    var145 = -0.03982519;
                } else {
                    var145 = -0.013533877;
                }
            } else {
                if (input[20] < -0.7048267) {
                    var145 = 0.031340037;
                } else {
                    var145 = -0.032620423;
                }
            }
        }
    } else {
        if (input[9] < -0.37580085) {
            if (input[19] < 0.9922857) {
                var145 = 0.067192584;
            } else {
                var145 = 0.012374768;
            }
        } else {
            var145 = -0.0048674503;
        }
    }
    float var146;
    if (input[20] < 1.4960337) {
        if (input[10] < 1.4941175) {
            if (input[63] < 1.3080688) {
                if (input[4] < 1.9806758) {
                    var146 = -0.018067526;
                } else {
                    var146 = 0.035903204;
                }
            } else {
                var146 = -0.041865315;
            }
        } else {
            if (input[10] < 2.1529698) {
                var146 = 0.01877493;
            } else {
                var146 = 0.06859834;
            }
        }
    } else {
        if (input[9] < -0.37580085) {
            if (input[19] < 0.9657952) {
                var146 = 0.06253597;
            } else {
                var146 = 0.018022643;
            }
        } else {
            var146 = -0.0071918443;
        }
    }
    float var147;
    if (input[20] < 1.4960337) {
        if (input[10] < 2.0173435) {
            if (input[61] < 0.7094756) {
                var147 = -0.040219963;
            } else {
                if (input[50] < 0.5464703) {
                    var147 = 0.008393096;
                } else {
                    var147 = -0.041695602;
                }
            }
        } else {
            var147 = 0.06055691;
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[10] < 0.51949996) {
                var147 = 0.06665183;
            } else {
                if (input[19] < 0.25055125) {
                    var147 = 0.060072653;
                } else {
                    var147 = 0.0123179825;
                }
            }
        } else {
            var147 = -0.015017973;
        }
    }
    float var148;
    if (input[20] < 1.5471656) {
        if (input[20] < -0.31451192) {
            if (input[30] < -0.46584964) {
                if (input[20] < -0.53701335) {
                    var148 = 0.02516734;
                } else {
                    var148 = 0.07025393;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var148 = -0.038628176;
                } else {
                    var148 = 0.035507668;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var148 = -0.03965747;
                } else {
                    var148 = -0.017566966;
                }
            } else {
                if (input[17] < 1.98753) {
                    var148 = -0.0388707;
                } else {
                    var148 = 0.031014906;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            var148 = 0.05685993;
        } else {
            var148 = 0.0069428766;
        }
    }
    float var149;
    if (input[20] < 1.4960337) {
        if (input[4] < 1.9806758) {
            if (input[10] < 1.604869) {
                if (input[20] < -1.0572747) {
                    var149 = -0.0020252727;
                } else {
                    var149 = -0.03463801;
                }
            } else {
                if (input[10] < 2.7033672) {
                    var149 = 0.009327435;
                } else {
                    var149 = 0.06049874;
                }
            }
        } else {
            if (input[61] < 0.7094756) {
                var149 = -0.0343324;
            } else {
                if (input[9] < -0.7904777) {
                    var149 = -0.018755361;
                } else {
                    var149 = 0.07196673;
                }
            }
        }
    } else {
        if (input[9] < -0.37580085) {
            if (input[3] < 2.4550867) {
                if (input[20] < 1.8295275) {
                    var149 = 0.0038889232;
                } else {
                    var149 = 0.045524616;
                }
            } else {
                var149 = 0.063011914;
            }
        } else {
            var149 = -0.009549427;
        }
    }
    float var150;
    if (input[61] < 0.7094756) {
        if (input[9] < -0.50538737) {
            var150 = 0.009336148;
        } else {
            var150 = -0.03860561;
        }
    } else {
        if (input[50] < 0.5466956) {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var150 = -0.0040103076;
                } else {
                    var150 = 0.05515153;
                }
            } else {
                if (input[9] < -0.92006415) {
                    var150 = 0.005812396;
                } else {
                    var150 = 0.06518795;
                }
            }
        } else {
            if (input[39] < -0.10203025) {
                var150 = -0.006137366;
            } else {
                var150 = -0.04064565;
            }
        }
    }
    float var151;
    if (input[40] < -0.18505788) {
        if (input[61] < 0.7094756) {
            if (input[9] < -0.50538737) {
                var151 = 0.022618668;
            } else {
                if (input[19] < -0.88854104) {
                    var151 = -0.007438083;
                } else {
                    var151 = -0.03950741;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[9] < 1.2829064) {
                    var151 = 0.021621358;
                } else {
                    var151 = -0.025991527;
                }
            } else {
                if (input[9] < -0.92006415) {
                    var151 = 0.022778401;
                } else {
                    var151 = 0.06459156;
                }
            }
        }
    } else {
        if (input[40] < 3.1076837) {
            if (input[27] < 1.6030349) {
                var151 = -0.038649514;
            } else {
                if (input[4] < 1.9806758) {
                    var151 = -0.030082988;
                } else {
                    var151 = 0.039267354;
                }
            }
        } else {
            var151 = 0.013196831;
        }
    }
    float var152;
    if (input[20] < 1.4960337) {
        if (input[30] < -0.9726981) {
            if (input[20] < -0.25342685) {
                if (input[9] < 1.2051545) {
                    var152 = 0.061481297;
                } else {
                    var152 = -0.01791863;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var152 = -0.03918487;
                } else {
                    var152 = 0.024775611;
                }
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var152 = -0.038887277;
                } else {
                    var152 = -0.020986194;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var152 = -0.03634805;
                } else {
                    var152 = 0.054371957;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[20] < 1.9495414) {
                if (input[14] < 2.6593368) {
                    var152 = -0.00059757783;
                } else {
                    var152 = 0.05209089;
                }
            } else {
                var152 = 0.056075063;
            }
        } else {
            var152 = 0.0010833786;
        }
    }
    float var153;
    if (input[39] < -0.10203025) {
        if (input[61] < 0.7094756) {
            if (input[9] < -0.50538737) {
                var153 = 0.016909031;
            } else {
                var153 = -0.035606384;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var153 = -0.0013058604;
                } else {
                    var153 = 0.047257338;
                }
            } else {
                if (input[19] < 1.1777194) {
                    var153 = 0.05776861;
                } else {
                    var153 = 0.0072866348;
                }
            }
        }
    } else {
        if (input[29] < -0.49652225) {
            if (input[50] < 0.2666023) {
                var153 = 0.04462195;
            } else {
                var153 = -0.03507882;
            }
        } else {
            if (input[4] < 1.9806758) {
                var153 = -0.040568665;
            } else {
                if (input[19] < -0.22627808) {
                    var153 = 0.012864634;
                } else {
                    var153 = -0.036187038;
                }
            }
        }
    }
    float var154;
    if (input[20] < 1.7198474) {
        if (input[30] < -0.9726981) {
            if (input[9] < 1.516162) {
                if (input[20] < -0.25342685) {
                    var154 = 0.048248105;
                } else {
                    var154 = -0.008538873;
                }
            } else {
                var154 = -0.028660519;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[30] < 2.0642085) {
                    var154 = -0.03539007;
                } else {
                    var154 = 0.0076457486;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var154 = -0.03033025;
                } else {
                    var154 = 0.054866113;
                }
            }
        }
    } else {
        if (input[9] < -0.45355275) {
            var154 = 0.048338436;
        } else {
            var154 = 0.010319217;
        }
    }
    float var155;
    if (input[2] < 2.2805028) {
        if (input[62] < 1.2772722) {
            if (input[9] < 0.7904777) {
                if (input[39] < -0.18218727) {
                    var155 = 0.035337448;
                } else {
                    var155 = -0.020986848;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var155 = -0.017471416;
                } else {
                    var155 = 0.021885663;
                }
            }
        } else {
            if (input[29] < -0.49652225) {
                var155 = 0.026342353;
            } else {
                if (input[14] < 2.6593368) {
                    var155 = -0.038666915;
                } else {
                    var155 = -0.012306214;
                }
            }
        }
    } else {
        var155 = -0.038517695;
    }
    float var156;
    if (input[20] < 1.4960337) {
        if (input[10] < 2.1529698) {
            if (input[64] < 1.1494536) {
                if (input[61] < 0.7094756) {
                    var156 = -0.033489533;
                } else {
                    var156 = 0.008545518;
                }
            } else {
                if (input[39] < 2.4629948) {
                    var156 = -0.032963634;
                } else {
                    var156 = 0.003358547;
                }
            }
        } else {
            var156 = 0.049640507;
        }
    } else {
        if (input[14] < 2.6593368) {
            if (input[4] < 1.9806758) {
                var156 = -0.016733494;
            } else {
                var156 = 0.0466646;
            }
        } else {
            var156 = 0.05635531;
        }
    }
    float var157;
    if (input[20] < 1.5471656) {
        if (input[61] < 0.7094756) {
            var157 = -0.03853282;
        } else {
            if (input[50] < 0.2666023) {
                if (input[4] < 1.9806758) {
                    var157 = 0.0015475393;
                } else {
                    var157 = 0.043654628;
                }
            } else {
                if (input[9] < 0.32396626) {
                    var157 = -0.040287606;
                } else {
                    var157 = -0.006281012;
                }
            }
        }
    } else {
        if (input[3] < 2.4550867) {
            if (input[4] < 1.9806758) {
                var157 = -0.015660847;
            } else {
                var157 = 0.04092692;
            }
        } else {
            var157 = 0.053427678;
        }
    }
    float var158;
    if (input[20] < 1.4960337) {
        if (input[30] < -0.9726981) {
            if (input[9] < 1.516162) {
                if (input[7] < 1.3351437) {
                    var158 = -0.0077272463;
                } else {
                    var158 = 0.044475403;
                }
            } else {
                var158 = -0.035407424;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var158 = -0.037882246;
                } else {
                    var158 = -0.01640798;
                }
            } else {
                if (input[20] < -0.5512885) {
                    var158 = 0.03496521;
                } else {
                    var158 = -0.033742476;
                }
            }
        }
    } else {
        if (input[14] < 2.6593368) {
            if (input[4] < 1.9806758) {
                if (input[10] < 0.14456107) {
                    var158 = -0.0011923382;
                } else {
                    var158 = -0.035452507;
                }
            } else {
                var158 = 0.040224355;
            }
        } else {
            var158 = 0.054474153;
        }
    }
    float var159;
    if (input[20] < 1.4960337) {
        if (input[30] < -0.9726981) {
            if (input[63] < 1.3080688) {
                if (input[9] < 1.334741) {
                    var159 = 0.035640836;
                } else {
                    var159 = -0.021448288;
                }
            } else {
                var159 = -0.03600053;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[20] < -1.0572747) {
                    var159 = -0.0028418067;
                } else {
                    var159 = -0.03412002;
                }
            } else {
                if (input[27] < 1.6030349) {
                    var159 = -0.029300792;
                } else {
                    var159 = 0.044122294;
                }
            }
        }
    } else {
        if (input[14] < 2.6593368) {
            if (input[4] < 1.9806758) {
                var159 = -0.018461633;
            } else {
                var159 = 0.04698384;
            }
        } else {
            var159 = 0.05279425;
        }
    }
    float var160;
    if (input[50] < 0.2666023) {
        if (input[61] < 0.7094756) {
            if (input[20] < 0.9909174) {
                if (input[19] < -0.9945031) {
                    var160 = -0.009570051;
                } else {
                    var160 = -0.038964774;
                }
            } else {
                var160 = 0.013159964;
            }
        } else {
            if (input[4] < 1.9806758) {
                if (input[14] < 2.6593368) {
                    var160 = -0.0009553527;
                } else {
                    var160 = 0.045623608;
                }
            } else {
                if (input[19] < 1.1777194) {
                    var160 = 0.048988365;
                } else {
                    var160 = 0.013588401;
                }
            }
        }
    } else {
        if (input[20] < 0.7150674) {
            var160 = -0.037073582;
        } else {
            var160 = -0.004622506;
        }
    }
    float var161;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[28] < 5.517119) {
                if (input[18] < 2.026182) {
                    var161 = -0.04448618;
                } else {
                    var161 = -0.028583545;
                }
            } else {
                var161 = 0.002394717;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[40] < -0.6192769) {
                    var161 = 0.14506878;
                } else {
                    var161 = -0.03242994;
                }
            } else {
                var161 = -0.041026752;
            }
        }
    } else {
        if (input[9] < -0.32396626) {
            if (input[10] < -0.22261979) {
                var161 = -0.03900045;
            } else {
                var161 = 0.08579484;
            }
        } else {
            if (input[62] < 1.2772722) {
                var161 = 0.13559532;
            } else {
                var161 = 0.27720883;
            }
        }
    }
    float var162;
    if (input[1] < 2.5803332) {
        if (input[21] < 3.1937437) {
            if (input[11] < 2.9742484) {
                if (input[60] < 2.7755299) {
                    var162 = -0.04174503;
                } else {
                    var162 = 0.0060256184;
                }
            } else {
                if (input[0] < -0.20595774) {
                    var162 = 0.05363855;
                } else {
                    var162 = -0.02139682;
                }
            }
        } else {
            if (input[39] < 0.565945) {
                var162 = 0.07957971;
            } else {
                var162 = -0.038420405;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[10] < 0.034257717) {
                if (input[37] < 2.8055813) {
                    var162 = 0.006058868;
                } else {
                    var162 = -0.030361904;
                }
            } else {
                if (input[20] < 0.5744899) {
                    var162 = 0.12820086;
                } else {
                    var162 = 0.0393076;
                }
            }
        } else {
            if (input[10] < -0.22261979) {
                var162 = 0.09269873;
            } else {
                var162 = 0.22627518;
            }
        }
    }
    float var163;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[21] < 3.1937437) {
                if (input[60] < 2.9324753) {
                    var163 = -0.04246908;
                } else {
                    var163 = -0.00083394785;
                }
            } else {
                var163 = 0.0046389718;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[0] < 0.4112265) {
                    var163 = 0.10747167;
                } else {
                    var163 = -0.03646801;
                }
            } else {
                if (input[39] < 1.2873583) {
                    var163 = -0.04228638;
                } else {
                    var163 = -0.008162863;
                }
            }
        }
    } else {
        if (input[9] < -0.53130466) {
            if (input[64] < 1.1494536) {
                var163 = 0.029817436;
            } else {
                var163 = -0.032319933;
            }
        } else {
            if (input[20] < 0.78798944) {
                var163 = 0.17581013;
            } else {
                var163 = 0.025733335;
            }
        }
    }
    float var164;
    if (input[21] < 3.1937437) {
        if (input[31] < 4.453898) {
            if (input[61] < 0.7094756) {
                if (input[10] < -0.009355413) {
                    var164 = -0.029945157;
                } else {
                    var164 = 0.0390298;
                }
            } else {
                if (input[28] < 5.517119) {
                    var164 = -0.040985446;
                } else {
                    var164 = 0.04280097;
                }
            }
        } else {
            if (input[20] < -0.7048267) {
                var164 = 0.15410556;
            } else {
                if (input[30] < 0.2919825) {
                    var164 = 0.0012873476;
                } else {
                    var164 = -0.036102317;
                }
            }
        }
    } else {
        if (input[30] < 0.6546135) {
            if (input[9] < -0.09071055) {
                var164 = -0.035628553;
            } else {
                var164 = 0.031496115;
            }
        } else {
            if (input[62] < 1.2772722) {
                var164 = 0.04579125;
            } else {
                var164 = 0.14231463;
            }
        }
    }
    float var165;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[10] < 1.8064055) {
                    var165 = -0.042944796;
                } else {
                    var165 = -0.008755449;
                }
            } else {
                var165 = 0.0030900857;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.43234998) {
                    var165 = 0.09874533;
                } else {
                    var165 = -0.035788223;
                }
            } else {
                if (input[10] < -0.9308024) {
                    var165 = -0.00818059;
                } else {
                    var165 = -0.04155775;
                }
            }
        }
    } else {
        if (input[9] < -0.71272576) {
            var165 = -0.017261844;
        } else {
            if (input[64] < 1.1494536) {
                var165 = 0.14075182;
            } else {
                if (input[62] < 1.2772722) {
                    var165 = -0.0044019194;
                } else {
                    var165 = 0.11575251;
                }
            }
        }
    }
    float var166;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[50] < 2.1963832) {
                if (input[21] < 3.1937437) {
                    var166 = -0.041532397;
                } else {
                    var166 = -0.0045159007;
                }
            } else {
                var166 = 0.008694717;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.43234998) {
                    var166 = 0.097517766;
                } else {
                    var166 = -0.03615711;
                }
            } else {
                if (input[9] < -0.9459815) {
                    var166 = -0.0075411135;
                } else {
                    var166 = -0.038500167;
                }
            }
        }
    } else {
        if (input[9] < -0.53130466) {
            if (input[10] < -0.22261979) {
                var166 = -0.03820775;
            } else {
                var166 = 0.046930455;
            }
        } else {
            if (input[20] < 0.88408655) {
                var166 = 0.120876685;
            } else {
                var166 = 0.037582677;
            }
        }
    }
    float var167;
    if (input[1] < 2.5803332) {
        if (input[21] < 3.1937437) {
            if (input[11] < 2.9742484) {
                if (input[50] < 2.1963832) {
                    var167 = -0.041543446;
                } else {
                    var167 = -0.00948485;
                }
            } else {
                if (input[30] < -0.95333534) {
                    var167 = 0.062570214;
                } else {
                    var167 = -0.029930316;
                }
            }
        } else {
            if (input[0] < 1.0284108) {
                if (input[10] < -0.015533148) {
                    var167 = 0.022421438;
                } else {
                    var167 = 0.08008979;
                }
            } else {
                var167 = -0.037649706;
            }
        }
    } else {
        if (input[9] < -0.53130466) {
            if (input[10] < -0.22261979) {
                var167 = -0.037746314;
            } else {
                var167 = 0.042983137;
            }
        } else {
            if (input[64] < 1.1494536) {
                if (input[29] < 0.9348864) {
                    var167 = 0.12349256;
                } else {
                    var167 = 0.057965845;
                }
            } else {
                if (input[30] < 0.27946177) {
                    var167 = 0.015587371;
                } else {
                    var167 = 0.078973934;
                }
            }
        }
    }
    float var168;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[50] < 2.1963832) {
                if (input[21] < 3.1937437) {
                    var168 = -0.041210406;
                } else {
                    var168 = -0.00484563;
                }
            } else {
                var168 = 0.010372843;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.43234998) {
                    var168 = 0.07493308;
                } else {
                    var168 = -0.03455739;
                }
            } else {
                if (input[20] < 0.48147592) {
                    var168 = -0.037331868;
                } else {
                    var168 = -0.0071160835;
                }
            }
        }
    } else {
        if (input[9] < -0.32396626) {
            if (input[40] < 1.275984) {
                if (input[40] < -0.5733511) {
                    var168 = -0.012021435;
                } else {
                    var168 = -0.037477084;
                }
            } else {
                var168 = 0.065054946;
            }
        } else {
            if (input[20] < 0.7736432) {
                var168 = 0.10598422;
            } else {
                var168 = 0.019093981;
            }
        }
    }
    float var169;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[10] < 1.8064055) {
                    var169 = -0.041964363;
                } else {
                    var169 = 0.007256161;
                }
            } else {
                var169 = 0.01935064;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.43234998) {
                    var169 = 0.06905788;
                } else {
                    var169 = -0.035268616;
                }
            } else {
                if (input[50] < 2.2215714) {
                    var169 = -0.03745348;
                } else {
                    var169 = -0.0073360438;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[30] < -0.95631146) {
                if (input[20] < 0.63964385) {
                    var169 = 0.093717694;
                } else {
                    var169 = 0.027441595;
                }
            } else {
                if (input[18] < 2.026182) {
                    var169 = -0.038984478;
                } else {
                    var169 = 0.032837722;
                }
            }
        } else {
            var169 = 0.092631646;
        }
    }
    float var170;
    if (input[1] < 2.5803332) {
        if (input[21] < 3.1937437) {
            if (input[11] < 2.9742484) {
                if (input[57] < 5.2387447) {
                    var170 = -0.03992292;
                } else {
                    var170 = 0.010467604;
                }
            } else {
                if (input[30] < -0.95333534) {
                    var170 = 0.059094213;
                } else {
                    var170 = -0.030361729;
                }
            }
        } else {
            if (input[39] < 0.43234998) {
                if (input[30] < 0.64426327) {
                    var170 = 0.008133429;
                } else {
                    var170 = 0.08066;
                }
            } else {
                var170 = -0.036716715;
            }
        }
    } else {
        if (input[9] < -0.53130466) {
            if (input[40] < 0.8050855) {
                var170 = -0.028951377;
            } else {
                var170 = 0.03497998;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[30] < -0.97496057) {
                    var170 = 0.06922657;
                } else {
                    var170 = 0.011468964;
                }
            } else {
                var170 = 0.09331272;
            }
        }
    }
    float var171;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[31] < 4.453898) {
                if (input[32] < 4.113393) {
                    var171 = -0.0413622;
                } else {
                    var171 = -0.0014080412;
                }
            } else {
                var171 = 0.00018421563;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[39] < 0.43234998) {
                    var171 = 0.064501226;
                } else {
                    var171 = -0.033915553;
                }
            } else {
                var171 = -0.033306908;
            }
        }
    } else {
        if (input[64] < 1.1494536) {
            if (input[19] < 0.14458917) {
                if (input[62] < 1.2772722) {
                    var171 = 0.01727852;
                } else {
                    var171 = 0.07289861;
                }
            } else {
                var171 = 0.08697021;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[61] < 0.7094756) {
                    var171 = -0.007500957;
                } else {
                    var171 = -0.03452979;
                }
            } else {
                var171 = 0.06266606;
            }
        }
    }
    float var172;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[18] < 2.026182) {
                    var172 = -0.042807408;
                } else {
                    var172 = -0.026626507;
                }
            } else {
                var172 = 0.0026164656;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[10] < 0.5973072) {
                    var172 = 0.06673788;
                } else {
                    var172 = -0.02680818;
                }
            } else {
                if (input[50] < 2.0879192) {
                    var172 = -0.036152467;
                } else {
                    var172 = -0.0069879554;
                }
            }
        }
    } else {
        if (input[64] < 1.1494536) {
            if (input[10] < -0.5462475) {
                var172 = 0.009253201;
            } else {
                if (input[29] < 0.9348864) {
                    var172 = 0.085242145;
                } else {
                    var172 = 0.0391381;
                }
            }
        } else {
            if (input[39] < 1.0201682) {
                if (input[10] < 0.034257717) {
                    var172 = -0.0337143;
                } else {
                    var172 = 0.0054750214;
                }
            } else {
                var172 = 0.043942425;
            }
        }
    }
    float var173;
    if (input[21] < 3.1937437) {
        if (input[50] < 2.2215714) {
            if (input[61] < 0.7094756) {
                if (input[0] < -0.20595774) {
                    var173 = 0.019399997;
                } else {
                    var173 = -0.02147549;
                }
            } else {
                if (input[39] < 2.1690857) {
                    var173 = -0.036155555;
                } else {
                    var173 = 0.01278948;
                }
            }
        } else {
            if (input[39] < 0.9667302) {
                var173 = -0.036390405;
            } else {
                if (input[49] < 2.3482625) {
                    var173 = 0.104605846;
                } else {
                    var173 = 0.045961693;
                }
            }
        }
    } else {
        if (input[10] < 0.044918414) {
            if (input[40] < -0.57282734) {
                var173 = 0.044921584;
            } else {
                if (input[39] < 1.2339202) {
                    var173 = -0.03506723;
                } else {
                    var173 = -0.0021420866;
                }
            }
        } else {
            var173 = 0.07292876;
        }
    }
    float var174;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[18] < 2.026182) {
                    var174 = -0.041249517;
                } else {
                    var174 = -0.021065693;
                }
            } else {
                var174 = 0.014653314;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[0] < 0.4112265) {
                    var174 = 0.044496696;
                } else {
                    var174 = -0.024539217;
                }
            } else {
                var174 = -0.034939464;
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[64] < 1.1494536) {
                if (input[61] < 0.7094756) {
                    var174 = 0.06128025;
                } else {
                    var174 = 0.014024605;
                }
            } else {
                if (input[61] < 0.7094756) {
                    var174 = 0.008686176;
                } else {
                    var174 = -0.03235768;
                }
            }
        } else {
            var174 = 0.0731205;
        }
    }
    float var175;
    if (input[61] < 0.7094756) {
        if (input[4] < 1.9806758) {
            if (input[3] < 2.4550867) {
                if (input[30] < 1.1807635) {
                    var175 = 0.05516151;
                } else {
                    var175 = -0.011029548;
                }
            } else {
                var175 = -0.038687356;
            }
        } else {
            var175 = -0.038971007;
        }
    } else {
        if (input[31] < 4.453898) {
            if (input[60] < 2.4317353) {
                if (input[21] < 3.1937437) {
                    var175 = -0.037856083;
                } else {
                    var175 = -0.007621861;
                }
            } else {
                var175 = 0.016655687;
            }
        } else {
            if (input[39] < 0.94001114) {
                var175 = 0.0027660695;
            } else {
                var175 = 0.057420924;
            }
        }
    }
    float var176;
    if (input[1] < 2.5803332) {
        if (input[21] < 3.1937437) {
            if (input[28] < 5.517119) {
                if (input[61] < 0.7094756) {
                    var176 = -0.023181634;
                } else {
                    var176 = -0.038745634;
                }
            } else {
                var176 = 0.035156183;
            }
        } else {
            if (input[39] < 0.565945) {
                if (input[30] < 0.7002754) {
                    var176 = 0.004809849;
                } else {
                    var176 = 0.070056446;
                }
            } else {
                var176 = -0.036188927;
            }
        }
    } else {
        if (input[9] < -0.32396626) {
            if (input[10] < 0.50920063) {
                if (input[10] < -0.2453406) {
                    var176 = -0.03856228;
                } else {
                    var176 = -0.004652426;
                }
            } else {
                var176 = 0.050953243;
            }
        } else {
            if (input[20] < 0.7736432) {
                if (input[20] < -1.0522838) {
                    var176 = 0.027359482;
                } else {
                    var176 = 0.07488266;
                }
            } else {
                var176 = 0.02030137;
            }
        }
    }
    float var177;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[10] < 0.34472337) {
                var177 = -0.040499378;
            } else {
                if (input[40] < -0.18871142) {
                    var177 = -0.029180657;
                } else {
                    var177 = 0.049976826;
                }
            }
        } else {
            if (input[0] < 0.4112265) {
                if (input[10] < 0.7706967) {
                    var177 = 0.045798834;
                } else {
                    var177 = -0.03840542;
                }
            } else {
                if (input[10] < -0.80466324) {
                    var177 = -0.0067518316;
                } else {
                    var177 = -0.038684785;
                }
            }
        }
    } else {
        if (input[64] < 1.1494536) {
            if (input[10] < -0.5184853) {
                var177 = 0.0060983407;
            } else {
                if (input[29] < 0.91383624) {
                    var177 = 0.07291786;
                } else {
                    var177 = 0.02250344;
                }
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[9] < -0.19437976) {
                    var177 = -0.03625404;
                } else {
                    var177 = -0.008840883;
                }
            } else {
                var177 = 0.044225067;
            }
        }
    }
    float var178;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[10] < 1.8064055) {
                    var178 = -0.039912663;
                } else {
                    var178 = -0.004367985;
                }
            } else {
                var178 = 0.0066402005;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[10] < 0.66429174) {
                    var178 = 0.04734259;
                } else {
                    var178 = -0.030851772;
                }
            } else {
                if (input[10] < -0.78258985) {
                    var178 = -0.0067997137;
                } else {
                    var178 = -0.033895884;
                }
            }
        }
    } else {
        if (input[9] < -0.8423123) {
            var178 = -0.025809655;
        } else {
            if (input[20] < 0.7736432) {
                if (input[9] < -0.32396626) {
                    var178 = 0.025532583;
                } else {
                    var178 = 0.061049078;
                }
            } else {
                var178 = -0.005262895;
            }
        }
    }
    float var179;
    if (input[61] < 0.7094756) {
        if (input[4] < 1.9806758) {
            if (input[3] < 2.4550867) {
                if (input[10] < 0.7706967) {
                    var179 = 0.051402897;
                } else {
                    var179 = -0.028286528;
                }
            } else {
                var179 = -0.037333813;
            }
        } else {
            var179 = -0.037932288;
        }
    } else {
        if (input[28] < 5.517119) {
            if (input[18] < 2.026182) {
                if (input[49] < 3.350589) {
                    var179 = -0.038837053;
                } else {
                    var179 = -0.0053885398;
                }
            } else {
                if (input[40] < 0.88055336) {
                    var179 = -0.017723922;
                } else {
                    var179 = 0.03806072;
                }
            }
        } else {
            var179 = 0.04794145;
        }
    }
    float var180;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[32] < 4.113393) {
                if (input[10] < 1.8064055) {
                    var180 = -0.039328396;
                } else {
                    var180 = 0.0012216166;
                }
            } else {
                var180 = 0.020981876;
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[10] < 0.6356693) {
                    var180 = 0.04624967;
                } else {
                    var180 = -0.02765374;
                }
            } else {
                if (input[10] < -0.8374585) {
                    var180 = -0.007211238;
                } else {
                    var180 = -0.032902446;
                }
            }
        }
    } else {
        if (input[9] < -0.8423123) {
            var180 = -0.021880927;
        } else {
            if (input[64] < 1.1494536) {
                if (input[29] < 0.9348864) {
                    var180 = 0.06490918;
                } else {
                    var180 = 0.025426075;
                }
            } else {
                if (input[62] < 1.2772722) {
                    var180 = -0.015328448;
                } else {
                    var180 = 0.048725016;
                }
            }
        }
    }
    float var181;
    if (input[1] < 2.5803332) {
        if (input[10] < 0.31247178) {
            if (input[2] < 2.2805028) {
                var181 = -0.039621506;
            } else {
                if (input[61] < 0.7094756) {
                    var181 = 0.028529426;
                } else {
                    var181 = -0.026596291;
                }
            }
        } else {
            if (input[18] < 2.026182) {
                if (input[10] < 0.7919338) {
                    var181 = 0.010418191;
                } else {
                    var181 = -0.036496818;
                }
            } else {
                var181 = 0.039571986;
            }
        }
    } else {
        if (input[9] < -0.8423123) {
            var181 = -0.018928576;
        } else {
            if (input[20] < 0.9088464) {
                if (input[40] < 1.275984) {
                    var181 = 0.038046375;
                } else {
                    var181 = 0.0642208;
                }
            } else {
                var181 = -0.0021062945;
            }
        }
    }
    float var182;
    if (input[1] < 2.5803332) {
        if (input[28] < 5.517119) {
            if (input[21] < 3.1937437) {
                if (input[11] < 2.9742484) {
                    var182 = -0.03630044;
                } else {
                    var182 = -0.007546302;
                }
            } else {
                if (input[39] < 0.565945) {
                    var182 = 0.028698744;
                } else {
                    var182 = -0.035231348;
                }
            }
        } else {
            var182 = 0.033475325;
        }
    } else {
        if (input[9] < -0.8423123) {
            var182 = -0.023981566;
        } else {
            if (input[64] < 1.1494536) {
                var182 = 0.05371433;
            } else {
                if (input[62] < 1.2772722) {
                    var182 = -0.014584574;
                } else {
                    var182 = 0.048844222;
                }
            }
        }
    }
    float var183;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[18] < 2.026182) {
                var183 = -0.03923179;
            } else {
                if (input[10] < 0.34472337) {
                    var183 = -0.033284336;
                } else {
                    var183 = 0.06413239;
                }
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[10] < 0.66429174) {
                    var183 = 0.036816083;
                } else {
                    var183 = -0.022141004;
                }
            } else {
                if (input[10] < -0.78258985) {
                    var183 = -0.006890517;
                } else {
                    var183 = -0.036857765;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[64] < 1.1494536) {
                if (input[30] < -0.99155277) {
                    var183 = 0.057952274;
                } else {
                    var183 = -0.0028816944;
                }
            } else {
                if (input[61] < 0.7094756) {
                    var183 = 0.0037763484;
                } else {
                    var183 = -0.03527776;
                }
            }
        } else {
            var183 = 0.05194433;
        }
    }
    float var184;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[10] < 0.41401717) {
                var184 = -0.03855916;
            } else {
                if (input[40] < -0.19055799) {
                    var184 = -0.02955238;
                } else {
                    var184 = 0.059998944;
                }
            }
        } else {
            if (input[0] < 0.4112265) {
                if (input[10] < 0.7706967) {
                    var184 = 0.0405552;
                } else {
                    var184 = -0.036023572;
                }
            } else {
                if (input[9] < -0.6608912) {
                    var184 = -0.006555615;
                } else {
                    var184 = -0.037256125;
                }
            }
        }
    } else {
        if (input[9] < -0.53130466) {
            if (input[10] < -0.22261979) {
                var184 = -0.03686271;
            } else {
                var184 = 0.024879226;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[64] < 1.1494536) {
                    var184 = 0.038804643;
                } else {
                    var184 = -0.013230198;
                }
            } else {
                var184 = 0.05696457;
            }
        }
    }
    float var185;
    if (input[1] < 2.5803332) {
        if (input[10] < 0.41401717) {
            if (input[2] < 2.2805028) {
                var185 = -0.038528707;
            } else {
                if (input[30] < -0.97229224) {
                    var185 = 0.040496722;
                } else {
                    var185 = -0.017442426;
                }
            }
        } else {
            if (input[18] < 2.026182) {
                if (input[10] < 0.7919338) {
                    var185 = 0.011098019;
                } else {
                    var185 = -0.0351166;
                }
            } else {
                var185 = 0.052162316;
            }
        }
    } else {
        if (input[9] < -0.8423123) {
            var185 = -0.03260237;
        } else {
            if (input[20] < 0.9088464) {
                if (input[9] < -0.32396626) {
                    var185 = 0.014997211;
                } else {
                    var185 = 0.04749;
                }
            } else {
                var185 = -0.008223737;
            }
        }
    }
    float var186;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[10] < 0.41401717) {
                var186 = -0.03806284;
            } else {
                if (input[40] < -0.19055799) {
                    var186 = -0.023689203;
                } else {
                    var186 = 0.057596087;
                }
            }
        } else {
            if (input[61] < 0.7094756) {
                if (input[64] < 1.1494536) {
                    var186 = 0.046162713;
                } else {
                    var186 = -0.0041513024;
                }
            } else {
                if (input[64] < 1.1494536) {
                    var186 = -0.034892444;
                } else {
                    var186 = -0.0081396615;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[64] < 1.1494536) {
                if (input[30] < -0.99155277) {
                    var186 = 0.048056424;
                } else {
                    var186 = 0.00063780166;
                }
            } else {
                if (input[9] < -0.16846246) {
                    var186 = -0.036634553;
                } else {
                    var186 = -0.00041653353;
                }
            }
        } else {
            if (input[9] < -0.53130466) {
                var186 = 0.009537107;
            } else {
                var186 = 0.054154243;
            }
        }
    }
    float var187;
    if (input[1] < 2.5803332) {
        if (input[10] < -0.10842756) {
            if (input[2] < 2.2805028) {
                var187 = -0.040307377;
            } else {
                if (input[19] < 0.43598488) {
                    var187 = -0.0322026;
                } else {
                    var187 = 0.021146722;
                }
            }
        } else {
            if (input[18] < 2.026182) {
                if (input[2] < 2.2805028) {
                    var187 = -0.03062089;
                } else {
                    var187 = 0.006568011;
                }
            } else {
                if (input[19] < -0.7295979) {
                    var187 = -0.017659187;
                } else {
                    var187 = 0.06634764;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[9] < -0.16846246) {
                if (input[10] < 0.009022939) {
                    var187 = -0.036164403;
                } else {
                    var187 = -0.0014279566;
                }
            } else {
                if (input[20] < -1.0402716) {
                    var187 = -0.0029714848;
                } else {
                    var187 = 0.042963102;
                }
            }
        } else {
            var187 = 0.048367247;
        }
    }
    float var188;
    if (input[10] < -0.22824281) {
        if (input[9] < 0.0129586505) {
            var188 = -0.039127782;
        } else {
            if (input[19] < 0.4889659) {
                if (input[9] < 0.58313924) {
                    var188 = -0.00824531;
                } else {
                    var188 = -0.03024291;
                }
            } else {
                var188 = 0.03558728;
            }
        }
    } else {
        if (input[40] < 0.7441797) {
            if (input[10] < 0.81369984) {
                if (input[7] < 1.3351437) {
                    var188 = 0.019951778;
                } else {
                    var188 = -0.024338314;
                }
            } else {
                var188 = -0.03052473;
            }
        } else {
            if (input[2] < 2.2805028) {
                if (input[20] < 0.018264074) {
                    var188 = 0.06019461;
                } else {
                    var188 = 0.02159148;
                }
            } else {
                var188 = -0.025150891;
            }
        }
    }
    float var189;
    if (input[1] < 2.5803332) {
        if (input[2] < 2.2805028) {
            if (input[10] < 0.11834034) {
                var189 = -0.038887534;
            } else {
                if (input[18] < 2.026182) {
                    var189 = -0.02813831;
                } else {
                    var189 = 0.0339346;
                }
            }
        } else {
            if (input[0] < 0.4112265) {
                if (input[10] < 0.6356693) {
                    var189 = 0.04571113;
                } else {
                    var189 = -0.027996432;
                }
            } else {
                if (input[40] < 1.4869717) {
                    var189 = -0.03585091;
                } else {
                    var189 = 0.0019235495;
                }
            }
        }
    } else {
        if (input[9] < -0.32396626) {
            if (input[40] < 1.5126574) {
                var189 = -0.030886995;
            } else {
                var189 = 0.04627798;
            }
        } else {
            if (input[20] < 0.7530199) {
                if (input[20] < -1.0402716) {
                    var189 = 0.026316535;
                } else {
                    var189 = 0.05455527;
                }
            } else {
                var189 = 0.01112632;
            }
        }
    }
    float var190;
    if (input[1] < 2.5803332) {
        if (input[11] < 2.9742484) {
            if (input[18] < 2.026182) {
                if (input[2] < 2.2805028) {
                    var190 = -0.040236544;
                } else {
                    var190 = -0.015457219;
                }
            } else {
                if (input[10] < 0.42244184) {
                    var190 = -0.017024286;
                } else {
                    var190 = 0.043492418;
                }
            }
        } else {
            if (input[30] < -0.95333534) {
                var190 = 0.03455204;
            } else {
                var190 = -0.010106202;
            }
        }
    } else {
        if (input[9] < -0.68680847) {
            var190 = -0.028856048;
        } else {
            if (input[62] < 1.2772722) {
                if (input[9] < -0.16846246) {
                    var190 = -0.014942939;
                } else {
                    var190 = 0.02162213;
                }
            } else {
                if (input[19] < 0.9657952) {
                    var190 = 0.05262447;
                } else {
                    var190 = 0.021523912;
                }
            }
        }
    }
    float var191;
    if (input[40] < 1.5126574) {
        if (input[61] < 0.7094756) {
            if (input[4] < 1.9806758) {
                if (input[3] < 2.4550867) {
                    var191 = 0.025301533;
                } else {
                    var191 = -0.033515967;
                }
            } else {
                var191 = -0.03408083;
            }
        } else {
            if (input[18] < 2.026182) {
                if (input[49] < 2.4685419) {
                    var191 = -0.034615126;
                } else {
                    var191 = -0.006998695;
                }
            } else {
                if (input[20] < -1.0422845) {
                    var191 = 0.028126368;
                } else {
                    var191 = -0.013472279;
                }
            }
        }
    } else {
        if (input[40] < 1.971883) {
            if (input[40] < 1.760213) {
                var191 = 0.018864352;
            } else {
                var191 = 0.052874334;
            }
        } else {
            if (input[39] < 1.6347054) {
                var191 = -0.008402425;
            } else {
                var191 = 0.026738023;
            }
        }
    }
    float var192;
    if (input[1] < 2.5803332) {
        if (input[10] < -0.14409588) {
            if (input[2] < 2.2805028) {
                var192 = -0.03964915;
            } else {
                if (input[20] < 0.06982703) {
                    var192 = -0.027136432;
                } else {
                    var192 = 0.009095187;
                }
            }
        } else {
            if (input[18] < 2.026182) {
                if (input[2] < 2.2805028) {
                    var192 = -0.030880623;
                } else {
                    var192 = 0.007077279;
                }
            } else {
                if (input[30] < 0.7002754) {
                    var192 = 0.006141697;
                } else {
                    var192 = 0.049043372;
                }
            }
        }
    } else {
        if (input[64] < 1.1494536) {
            if (input[10] < 0.009022939) {
                if (input[49] < 1.4261224) {
                    var192 = 0.00021327962;
                } else {
                    var192 = 0.03854745;
                }
            } else {
                var192 = 0.048904255;
            }
        } else {
            if (input[29] < -0.622823) {
                var192 = -0.029884564;
            } else {
                if (input[10] < 0.034257717) {
                    var192 = -0.014190913;
                } else {
                    var192 = 0.027904533;
                }
            }
        }
    }
    float var193;
    if (input[2] < 2.2805028) {
        if (input[22] < 3.6998007) {
            if (input[10] < 0.73348427) {
                if (input[21] < 3.1937437) {
                    var193 = -0.042654183;
                } else {
                    var193 = -0.015914863;
                }
            } else {
                if (input[10] < 1.4473417) {
                    var193 = 0.03616717;
                } else {
                    var193 = -0.033607654;
                }
            }
        } else {
            if (input[40] < 0.16831428) {
                var193 = 0.08940307;
            } else {
                var193 = -0.0115356;
            }
        }
    } else {
        if (input[61] < 0.7094756) {
            if (input[62] < 1.2772722) {
                var193 = 0.069732316;
            } else {
                var193 = 0.2531085;
            }
        } else {
            if (input[49] < 2.1077044) {
                if (input[10] < -0.16362199) {
                    var193 = -0.041534398;
                } else {
                    var193 = 0.021213686;
                }
            } else {
                var193 = 0.082215;
            }
        }
    }
    float var194;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[20] < -0.99492675) {
                if (input[30] < 0.92782205) {
                    var194 = -0.033997215;
                } else {
                    var194 = 0.08153171;
                }
            } else {
                if (input[9] < 1.4902447) {
                    var194 = -0.043835785;
                } else {
                    var194 = -0.011418492;
                }
            }
        } else {
            if (input[40] < -0.5733511) {
                if (input[19] < 0.8333427) {
                    var194 = 0.10606437;
                } else {
                    var194 = 0.0;
                }
            } else {
                var194 = -0.03644406;
            }
        }
    } else {
        if (input[61] < 0.7094756) {
            if (input[62] < 1.2772722) {
                var194 = 0.06297525;
            } else {
                var194 = 0.20723677;
            }
        } else {
            if (input[19] < 0.6214185) {
                if (input[37] < 2.8055813) {
                    var194 = 0.05361355;
                } else {
                    var194 = -0.016458292;
                }
            } else {
                var194 = -0.040488657;
            }
        }
    }
    float var195;
    if (input[22] < 3.6998007) {
        if (input[21] < 3.1937437) {
            if (input[30] < -0.6543729) {
                if (input[61] < 0.7094756) {
                    var195 = 0.021477198;
                } else {
                    var195 = -0.031576574;
                }
            } else {
                if (input[20] < -0.99492675) {
                    var195 = -0.02866783;
                } else {
                    var195 = -0.042853806;
                }
            }
        } else {
            if (input[29] < 0.9348864) {
                if (input[39] < -0.42265838) {
                    var195 = 0.040198043;
                } else {
                    var195 = -0.040925488;
                }
            } else {
                var195 = 0.14472757;
            }
        }
    } else {
        if (input[30] < 0.9580393) {
            if (input[40] < -0.047059186) {
                var195 = 0.054453254;
            } else {
                var195 = -0.03483714;
            }
        } else {
            var195 = 0.14618692;
        }
    }
    float var196;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[50] < 2.1406887) {
                if (input[10] < 0.51949996) {
                    var196 = -0.04264417;
                } else {
                    var196 = -0.02254651;
                }
            } else {
                if (input[30] < 0.6286199) {
                    var196 = -0.03383928;
                } else {
                    var196 = 0.030888338;
                }
            }
        } else {
            if (input[40] < -0.5733511) {
                if (input[20] < 0.7530199) {
                    var196 = 0.019681444;
                } else {
                    var196 = 0.11241092;
                }
            } else {
                var196 = -0.03207331;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[10] < -0.2453406) {
                var196 = -0.04094042;
            } else {
                if (input[9] < -0.22029705) {
                    var196 = -0.02316001;
                } else {
                    var196 = 0.084218234;
                }
            }
        } else {
            if (input[62] < 1.2772722) {
                var196 = 0.066515386;
            } else {
                var196 = 0.14847343;
            }
        }
    }
    float var197;
    if (input[2] < 2.2805028) {
        if (input[22] < 3.6998007) {
            if (input[10] < 0.23407957) {
                if (input[21] < 3.1937437) {
                    var197 = -0.042834077;
                } else {
                    var197 = -0.0122293215;
                }
            } else {
                if (input[12] < 2.680046) {
                    var197 = -0.021241922;
                } else {
                    var197 = 0.04956879;
                }
            }
        } else {
            if (input[29] < 0.534934) {
                var197 = -0.008704754;
            } else {
                var197 = 0.090745874;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[10] < -0.2453406) {
                var197 = -0.040949266;
            } else {
                if (input[29] < -0.622823) {
                    var197 = -0.013096177;
                } else {
                    var197 = 0.058977332;
                }
            }
        } else {
            if (input[10] < 0.6356693) {
                if (input[62] < 1.2772722) {
                    var197 = 0.007736274;
                } else {
                    var197 = 0.11429736;
                }
            } else {
                var197 = 0.15378222;
            }
        }
    }
    float var198;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[10] < 0.5973072) {
                var198 = -0.04164784;
            } else {
                if (input[10] < 1.3841438) {
                    var198 = 0.018204637;
                } else {
                    var198 = -0.03549908;
                }
            }
        } else {
            if (input[40] < -0.5733511) {
                if (input[29] < 0.68228483) {
                    var198 = 0.014976917;
                } else {
                    var198 = 0.09682233;
                }
            } else {
                if (input[31] < 4.453898) {
                    var198 = -0.03630764;
                } else {
                    var198 = -0.012142994;
                }
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[10] < -0.2453406) {
                var198 = -0.040672373;
            } else {
                if (input[9] < -0.16846246) {
                    var198 = -0.014337678;
                } else {
                    var198 = 0.047419872;
                }
            }
        } else {
            if (input[10] < 0.5973072) {
                if (input[9] < 0.55722195) {
                    var198 = 0.025598945;
                } else {
                    var198 = 0.1136611;
                }
            } else {
                var198 = 0.13138096;
            }
        }
    }
    float var199;
    if (input[2] < 2.2805028) {
        if (input[22] < 3.6998007) {
            if (input[10] < 0.23407957) {
                if (input[21] < 3.1937437) {
                    var199 = -0.041907433;
                } else {
                    var199 = -0.0066790623;
                }
            } else {
                if (input[64] < 1.1494536) {
                    var199 = -0.020854821;
                } else {
                    var199 = 0.014736938;
                }
            }
        } else {
            if (input[20] < -1.0402716) {
                var199 = 0.079846226;
            } else {
                var199 = -0.004635662;
            }
        }
    } else {
        if (input[10] < -0.3598092) {
            var199 = -0.038589306;
        } else {
            if (input[62] < 1.2772722) {
                if (input[10] < 0.5399476) {
                    var199 = 0.0011480392;
                } else {
                    var199 = 0.0645645;
                }
            } else {
                var199 = 0.118936785;
            }
        }
    }
    float var200;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[7] < 1.3351437) {
                var200 = -0.043171033;
            } else {
                if (input[18] < 2.026182) {
                    var200 = -0.031665467;
                } else {
                    var200 = 0.02954598;
                }
            }
        } else {
            if (input[40] < -0.5733511) {
                if (input[20] < 0.7736432) {
                    var200 = 0.00073000026;
                } else {
                    var200 = 0.08433835;
                }
            } else {
                var200 = -0.03382738;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[20] < -0.4344655) {
                var200 = 0.018355317;
            } else {
                var200 = -0.033243332;
            }
        } else {
            if (input[39] < -0.4760964) {
                if (input[19] < 0.54194695) {
                    var200 = 0.01607388;
                } else {
                    var200 = 0.07860005;
                }
            } else {
                var200 = 0.09757567;
            }
        }
    }
    float var201;
    if (input[10] < 0.23407957) {
        if (input[21] < 3.1937437) {
            if (input[22] < 3.6998007) {
                var201 = -0.040638767;
            } else {
                if (input[10] < -0.2932521) {
                    var201 = -0.037728928;
                } else {
                    var201 = 0.035399877;
                }
            }
        } else {
            if (input[9] < 0.22029705) {
                if (input[29] < 0.4086332) {
                    var201 = -0.037320655;
                } else {
                    var201 = 0.004632228;
                }
            } else {
                var201 = 0.07030981;
            }
        }
    } else {
        if (input[22] < 3.6998007) {
            if (input[63] < 1.3080688) {
                if (input[29] < 0.15603168) {
                    var201 = -0.027192902;
                } else {
                    var201 = 0.041436825;
                }
            } else {
                if (input[10] < 0.73348427) {
                    var201 = 0.0009374896;
                } else {
                    var201 = 0.1101125;
                }
            }
        } else {
            var201 = 0.091363944;
        }
    }
    float var202;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[30] < 0.92782205) {
                var202 = -0.03767117;
            } else {
                if (input[9] < -0.0129586505) {
                    var202 = -0.032405872;
                } else {
                    var202 = 0.06145085;
                }
            }
        } else {
            if (input[0] < 0.4112265) {
                if (input[29] < 0.45073345) {
                    var202 = 0.014390054;
                } else {
                    var202 = 0.084160805;
                }
            } else {
                if (input[39] < 0.512507) {
                    var202 = -0.0050470387;
                } else {
                    var202 = -0.036956478;
                }
            }
        }
    } else {
        if (input[62] < 1.2772722) {
            if (input[9] < -0.37580085) {
                var202 = -0.03921214;
            } else {
                if (input[29] < -0.22287059) {
                    var202 = 0.053901296;
                } else {
                    var202 = -0.0017882505;
                }
            }
        } else {
            if (input[39] < -0.36922035) {
                var202 = 0.029158354;
            } else {
                var202 = 0.08862707;
            }
        }
    }
    float var203;
    if (input[22] < 3.6998007) {
        if (input[18] < 2.026182) {
            if (input[20] < 0.7736432) {
                if (input[28] < 5.517119) {
                    var203 = -0.04003482;
                } else {
                    var203 = 0.018988352;
                }
            } else {
                if (input[61] < 0.7094756) {
                    var203 = 0.08072412;
                } else {
                    var203 = -0.027830455;
                }
            }
        } else {
            if (input[40] < 1.0358292) {
                if (input[19] < -0.91503155) {
                    var203 = 0.03127441;
                } else {
                    var203 = -0.021394664;
                }
            } else {
                if (input[29] < 0.97698665) {
                    var203 = 0.008005288;
                } else {
                    var203 = 0.07088709;
                }
            }
        }
    } else {
        if (input[30] < 0.2610831) {
            var203 = 0.0016717929;
        } else {
            if (input[19] < -0.5176738) {
                var203 = 0.027519248;
            } else {
                var203 = 0.082634695;
            }
        }
    }
    float var204;
    if (input[2] < 2.2805028) {
        if (input[10] < 0.66429174) {
            if (input[22] < 3.6998007) {
                if (input[40] < 1.971883) {
                    var204 = -0.038757715;
                } else {
                    var204 = -0.0010053162;
                }
            } else {
                if (input[20] < -1.0402716) {
                    var204 = 0.07587206;
                } else {
                    var204 = -0.03715572;
                }
            }
        } else {
            if (input[12] < 2.680046) {
                if (input[30] < 0.42862386) {
                    var204 = -0.027707616;
                } else {
                    var204 = 0.033420473;
                }
            } else {
                var204 = 0.09004212;
            }
        }
    } else {
        if (input[10] < -0.3598092) {
            var204 = -0.037593544;
        } else {
            if (input[62] < 1.2772722) {
                if (input[9] < -0.19437976) {
                    var204 = -0.012354759;
                } else {
                    var204 = 0.03971931;
                }
            } else {
                var204 = 0.08392535;
            }
        }
    }
    float var205;
    if (input[10] < -0.21035035) {
        if (input[49] < 3.3104959) {
            if (input[1] < 2.5803332) {
                var205 = -0.04127578;
            } else {
                if (input[49] < 0.02286557) {
                    var205 = -0.0011575181;
                } else {
                    var205 = -0.032479156;
                }
            }
        } else {
            var205 = -0.0016536608;
        }
    } else {
        if (input[22] < 3.6998007) {
            if (input[59] < 0.6248457) {
                if (input[10] < 0.23407957) {
                    var205 = -0.027474718;
                } else {
                    var205 = -0.001528326;
                }
            } else {
                var205 = 0.0568493;
            }
        } else {
            var205 = 0.07222092;
        }
    }
    float var206;
    if (input[22] < 3.6998007) {
        if (input[32] < 4.113393) {
            if (input[10] < 0.5973072) {
                if (input[21] < 3.1937437) {
                    var206 = -0.037377875;
                } else {
                    var206 = -0.000597089;
                }
            } else {
                if (input[10] < 1.4473417) {
                    var206 = 0.036847744;
                } else {
                    var206 = -0.035205524;
                }
            }
        } else {
            if (input[20] < -0.6063778) {
                var206 = 0.07184667;
            } else {
                if (input[20] < 0.22785525) {
                    var206 = -0.033182774;
                } else {
                    var206 = -0.008228641;
                }
            }
        }
    } else {
        if (input[10] < -0.3518491) {
            var206 = -0.0363152;
        } else {
            if (input[39] < 1.4743913) {
                var206 = 0.07829943;
            } else {
                var206 = 0.037275527;
            }
        }
    }
    float var207;
    if (input[10] < 0.23407957) {
        if (input[21] < 3.1937437) {
            if (input[22] < 3.6998007) {
                var207 = -0.03973047;
            } else {
                if (input[10] < -0.2932521) {
                    var207 = -0.03563112;
                } else {
                    var207 = 0.037491057;
                }
            }
        } else {
            if (input[29] < 0.82963574) {
                if (input[40] < 0.36314937) {
                    var207 = 0.008307516;
                } else {
                    var207 = -0.036625445;
                }
            } else {
                var207 = 0.068150565;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[29] < 0.15603168) {
                var207 = -0.02887221;
            } else {
                if (input[10] < 1.1627265) {
                    var207 = 0.063798115;
                } else {
                    var207 = 0.010792986;
                }
            }
        } else {
            if (input[10] < 0.6356693) {
                if (input[64] < 1.1494536) {
                    var207 = -0.017868228;
                } else {
                    var207 = 0.03761739;
                }
            } else {
                if (input[20] < 0.78798944) {
                    var207 = 0.035908725;
                } else {
                    var207 = 0.08305727;
                }
            }
        }
    }
    float var208;
    if (input[10] < 0.24920927) {
        if (input[21] < 3.1937437) {
            if (input[1] < 2.5803332) {
                if (input[10] < -0.04369107) {
                    var208 = -0.04124029;
                } else {
                    var208 = -0.019989045;
                }
            } else {
                if (input[61] < 0.7094756) {
                    var208 = 0.028044203;
                } else {
                    var208 = -0.03562949;
                }
            }
        } else {
            if (input[29] < 0.68228483) {
                var208 = -0.03127885;
            } else {
                var208 = 0.05214508;
            }
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[12] < 2.680046) {
                if (input[29] < 0.15603168) {
                    var208 = -0.031310085;
                } else {
                    var208 = 0.028114429;
                }
            } else {
                if (input[10] < 0.73348427) {
                    var208 = -0.016612928;
                } else {
                    var208 = 0.09060327;
                }
            }
        } else {
            if (input[30] < -0.73328865) {
                var208 = 0.0149249155;
            } else {
                var208 = 0.066909365;
            }
        }
    }
    float var209;
    if (input[2] < 2.2805028) {
        if (input[22] < 3.6998007) {
            if (input[12] < 2.680046) {
                if (input[20] < -0.99492675) {
                    var209 = -0.017459327;
                } else {
                    var209 = -0.04116342;
                }
            } else {
                if (input[29] < -0.622823) {
                    var209 = 0.048193622;
                } else {
                    var209 = -0.022356037;
                }
            }
        } else {
            if (input[39] < -0.18218727) {
                var209 = 0.046646662;
            } else {
                var209 = -0.010973931;
            }
        }
    } else {
        if (input[63] < 1.3080688) {
            if (input[19] < 0.6214185) {
                if (input[17] < 1.98753) {
                    var209 = -0.0059390133;
                } else {
                    var209 = 0.03603654;
                }
            } else {
                var209 = -0.03659875;
            }
        } else {
            if (input[0] < 0.4112265) {
                if (input[20] < 0.8034087) {
                    var209 = 0.005092027;
                } else {
                    var209 = 0.058888387;
                }
            } else {
                var209 = 0.061855663;
            }
        }
    }
    float var210;
    if (input[10] < 0.6356693) {
        if (input[18] < 2.026182) {
            if (input[31] < 4.453898) {
                if (input[1] < 2.5803332) {
                    var210 = -0.039835956;
                } else {
                    var210 = -0.020279756;
                }
            } else {
                var210 = 0.023665769;
            }
        } else {
            if (input[10] < -0.392382) {
                var210 = -0.038320575;
            } else {
                if (input[9] < 0.6608912) {
                    var210 = 0.006398555;
                } else {
                    var210 = 0.06818127;
                }
            }
        }
    } else {
        if (input[61] < 0.7094756) {
            if (input[20] < 0.78798944) {
                var210 = 0.033754602;
            } else {
                var210 = 0.071583055;
            }
        } else {
            if (input[10] < 0.9175525) {
                var210 = 0.060066674;
            } else {
                if (input[10] < 1.604869) {
                    var210 = 0.00848557;
                } else {
                    var210 = -0.033740032;
                }
            }
        }
    }
    float var211;
    if (input[2] < 2.2805028) {
        if (input[10] < 0.23407957) {
            if (input[1] < 2.5803332) {
                if (input[50] < 2.110076) {
                    var211 = -0.040261455;
                } else {
                    var211 = -0.013162283;
                }
            } else {
                if (input[0] < 0.4112265) {
                    var211 = 0.025180476;
                } else {
                    var211 = -0.032076083;
                }
            }
        } else {
            if (input[10] < 1.3841438) {
                if (input[62] < 1.2772722) {
                    var211 = 0.020242054;
                } else {
                    var211 = -0.02360447;
                }
            } else {
                var211 = -0.033941634;
            }
        }
    } else {
        if (input[10] < -0.3598092) {
            var211 = -0.03421811;
        } else {
            if (input[62] < 1.2772722) {
                if (input[63] < 1.3080688) {
                    var211 = -0.015164606;
                } else {
                    var211 = 0.04045461;
                }
            } else {
                var211 = 0.063800804;
            }
        }
    }
    float var212;
    if (input[22] < 3.6998007) {
        if (input[21] < 3.1937437) {
            if (input[20] < 0.78798944) {
                if (input[30] < 0.92782205) {
                    var212 = -0.03528985;
                } else {
                    var212 = 0.0017716694;
                }
            } else {
                if (input[9] < -0.37580085) {
                    var212 = -0.03470501;
                } else {
                    var212 = 0.04373278;
                }
            }
        } else {
            if (input[19] < -0.7031074) {
                if (input[9] < 0.22029705) {
                    var212 = 0.011519575;
                } else {
                    var212 = 0.07819931;
                }
            } else {
                if (input[40] < -0.5735405) {
                    var212 = -0.0065479577;
                } else {
                    var212 = -0.03795919;
                }
            }
        }
    } else {
        if (input[30] < 1.0559157) {
            if (input[9] < -0.0129586505) {
                var212 = -0.019846495;
            } else {
                var212 = 0.025908753;
            }
        } else {
            var212 = 0.059498347;
        }
    }
    float var213;
    if (input[10] < -0.3518491) {
        if (input[1] < 2.5803332) {
            var213 = -0.040490694;
        } else {
            var213 = -0.0048004603;
        }
    } else {
        if (input[22] < 3.6998007) {
            if (input[18] < 2.026182) {
                if (input[20] < 0.7736432) {
                    var213 = -0.026011357;
                } else {
                    var213 = 0.01040558;
                }
            } else {
                if (input[19] < -0.80906945) {
                    var213 = 0.051678836;
                } else {
                    var213 = 0.003623967;
                }
            }
        } else {
            if (input[19] < -0.78257895) {
                var213 = 0.009465885;
            } else {
                var213 = 0.05885726;
            }
        }
    }
    float var214;
    if (input[10] < 0.65285516) {
        if (input[49] < 3.470868) {
            if (input[18] < 2.026182) {
                if (input[20] < 0.7736432) {
                    var214 = -0.038629394;
                } else {
                    var214 = -0.015541198;
                }
            } else {
                if (input[32] < 4.113393) {
                    var214 = -0.015136346;
                } else {
                    var214 = 0.041688263;
                }
            }
        } else {
            var214 = 0.037739217;
        }
    } else {
        if (input[61] < 0.7094756) {
            var214 = 0.057858955;
        } else {
            if (input[10] < 1.604869) {
                if (input[30] < 0.92782205) {
                    var214 = -0.0011302509;
                } else {
                    var214 = 0.0693394;
                }
            } else {
                var214 = -0.031383492;
            }
        }
    }
    float var215;
    if (input[2] < 2.2805028) {
        if (input[1] < 2.5803332) {
            if (input[10] < 0.73348427) {
                if (input[18] < 2.026182) {
                    var215 = -0.04114185;
                } else {
                    var215 = -0.01708096;
                }
            } else {
                if (input[10] < 1.5448718) {
                    var215 = 0.018726412;
                } else {
                    var215 = -0.036501847;
                }
            }
        } else {
            if (input[39] < 0.35219294) {
                if (input[29] < 0.7664854) {
                    var215 = 0.0063754255;
                } else {
                    var215 = 0.061276395;
                }
            } else {
                var215 = -0.033711467;
            }
        }
    } else {
        if (input[10] < -0.36631098) {
            var215 = -0.033029918;
        } else {
            if (input[62] < 1.2772722) {
                if (input[30] < -0.45314145) {
                    var215 = 0.041051578;
                } else {
                    var215 = -0.0043028668;
                }
            } else {
                var215 = 0.058973677;
            }
        }
    }
    float var216;
    if (input[10] < -0.21035035) {
        if (input[1] < 2.5803332) {
            var216 = -0.039730374;
        } else {
            var216 = -0.012066824;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[12] < 2.680046) {
                if (input[18] < 2.026182) {
                    var216 = -0.031613458;
                } else {
                    var216 = 0.020872587;
                }
            } else {
                if (input[20] < 0.7736432) {
                    var216 = -0.024657816;
                } else {
                    var216 = 0.058171775;
                }
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[29] < -0.58072275) {
                    var216 = 0.0399794;
                } else {
                    var216 = -0.014214449;
                }
            } else {
                var216 = 0.056428477;
            }
        }
    }
    float var217;
    if (input[10] < 0.23407957) {
        if (input[18] < 2.026182) {
            if (input[39] < 2.3561187) {
                var217 = -0.036439694;
            } else {
                var217 = -0.0063658534;
            }
        } else {
            if (input[10] < -0.4063436) {
                var217 = -0.03634393;
            } else {
                if (input[30] < 0.5584569) {
                    var217 = 0.0303266;
                } else {
                    var217 = -0.020383805;
                }
            }
        }
    } else {
        if (input[22] < 3.6998007) {
            if (input[10] < 1.8064055) {
                if (input[18] < 2.026182) {
                    var217 = -0.0031180035;
                } else {
                    var217 = 0.04192664;
                }
            } else {
                var217 = -0.03589687;
            }
        } else {
            var217 = 0.05146225;
        }
    }
    float var218;
    if (input[22] < 3.6998007) {
        if (input[61] < 0.7094756) {
            if (input[4] < 1.9806758) {
                if (input[3] < 2.4550867) {
                    var218 = 0.038086247;
                } else {
                    var218 = -0.035783228;
                }
            } else {
                var218 = -0.0359287;
            }
        } else {
            if (input[19] < -0.9945031) {
                if (input[29] < -0.24392073) {
                    var218 = -0.018028509;
                } else {
                    var218 = 0.060525995;
                }
            } else {
                if (input[28] < 5.517119) {
                    var218 = -0.031902134;
                } else {
                    var218 = 0.011789528;
                }
            }
        }
    } else {
        if (input[30] < 0.9580393) {
            if (input[30] < 0.34069866) {
                var218 = 0.029033657;
            } else {
                var218 = -0.011791413;
            }
        } else {
            var218 = 0.051391236;
        }
    }
    float var219;
    if (input[10] < -0.21035035) {
        if (input[21] < 3.1937437) {
            var219 = -0.03838457;
        } else {
            var219 = 0.009637863;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[22] < 3.6998007) {
                if (input[9] < -0.0129586505) {
                    var219 = -0.025239643;
                } else {
                    var219 = 0.0045230207;
                }
            } else {
                var219 = 0.030601734;
            }
        } else {
            if (input[64] < 1.1494536) {
                if (input[39] < 0.43234998) {
                    var219 = 0.0077275774;
                } else {
                    var219 = 0.03715202;
                }
            } else {
                if (input[20] < -0.9982272) {
                    var219 = 0.026892116;
                } else {
                    var219 = 0.056239452;
                }
            }
        }
    }
    float var220;
    if (input[10] < -0.21035035) {
        if (input[1] < 2.5803332) {
            var220 = -0.03757506;
        } else {
            var220 = -0.0013434676;
        }
    } else {
        if (input[4] < 1.9806758) {
            if (input[39] < 0.88657314) {
                if (input[20] < 0.7736432) {
                    var220 = -0.009197507;
                } else {
                    var220 = 0.030496346;
                }
            } else {
                if (input[60] < -0.24416713) {
                    var220 = 0.046197202;
                } else {
                    var220 = 0.010355749;
                }
            }
        } else {
            var220 = -0.035628844;
        }
    }
    float var221;
    if (input[10] < -0.3518491) {
        if (input[1] < 2.5803332) {
            var221 = -0.039155524;
        } else {
            var221 = 0.00028257264;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[22] < 3.6998007) {
                if (input[12] < 2.680046) {
                    var221 = -0.022822442;
                } else {
                    var221 = 0.021318905;
                }
            } else {
                if (input[19] < -0.78257895) {
                    var221 = -0.0012167644;
                } else {
                    var221 = 0.045270078;
                }
            }
        } else {
            if (input[29] < -0.6859734) {
                var221 = 0.0011452492;
            } else {
                if (input[20] < -1.0530376) {
                    var221 = 0.0052195513;
                } else {
                    var221 = 0.047280457;
                }
            }
        }
    }
    float var222;
    if (input[10] < -0.21035035) {
        if (input[21] < 3.1937437) {
            if (input[9] < 0.7904777) {
                var222 = -0.038957585;
            } else {
                var222 = -0.016723288;
            }
        } else {
            var222 = 0.008150592;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[18] < 2.026182) {
                if (input[10] < 0.5973072) {
                    var222 = -0.031422473;
                } else {
                    var222 = 0.004999121;
                }
            } else {
                if (input[9] < 0.73864305) {
                    var222 = 0.010609755;
                } else {
                    var222 = 0.05082293;
                }
            }
        } else {
            if (input[40] < -0.5675965) {
                if (input[10] < 0.6356693) {
                    var222 = -0.013263243;
                } else {
                    var222 = 0.03618061;
                }
            } else {
                if (input[19] < -0.6501264) {
                    var222 = 0.03248458;
                } else {
                    var222 = 0.06472334;
                }
            }
        }
    }
    float var223;
    if (input[10] < -0.21035035) {
        if (input[21] < 3.1937437) {
            if (input[1] < 2.5803332) {
                var223 = -0.03992401;
            } else {
                var223 = -0.012257934;
            }
        } else {
            var223 = 0.008755736;
        }
    } else {
        if (input[2] < 2.2805028) {
            if (input[18] < 2.026182) {
                if (input[12] < 2.680046) {
                    var223 = -0.030635318;
                } else {
                    var223 = 0.017689848;
                }
            } else {
                if (input[19] < -0.6766169) {
                    var223 = 0.0022937974;
                } else {
                    var223 = 0.044593163;
                }
            }
        } else {
            if (input[9] < 0.27213165) {
                if (input[64] < 1.1494536) {
                    var223 = 0.0029984985;
                } else {
                    var223 = 0.040162425;
                }
            } else {
                var223 = 0.055517793;
            }
        }
    }
    float var224;
    if (input[2] < 2.2805028) {
        if (input[30] < 0.92782205) {
            if (input[12] < 2.680046) {
                if (input[22] < 3.6998007) {
                    var224 = -0.033667177;
                } else {
                    var224 = 0.0037591385;
                }
            } else {
                if (input[30] < -0.97129357) {
                    var224 = 0.031151628;
                } else {
                    var224 = -0.027564673;
                }
            }
        } else {
            if (input[30] < 1.5176667) {
                if (input[62] < 1.2772722) {
                    var224 = 0.053579096;
                } else {
                    var224 = 0.002622942;
                }
            } else {
                var224 = -0.027190125;
            }
        }
    } else {
        if (input[9] < -0.34988356) {
            if (input[0] < 0.4112265) {
                var224 = -0.030789355;
            } else {
                var224 = 0.000060303835;
            }
        } else {
            if (input[62] < 1.2772722) {
                if (input[29] < -0.58072275) {
                    var224 = 0.038390525;
                } else {
                    var224 = -0.0009958938;
                }
            } else {
                var224 = 0.049314216;
            }
        }
    }
    float var225;
    if (input[30] < 1.5461757) {
        if (input[10] < 1.2304215) {
            if (input[38] < 7.5370054) {
                if (input[2] < 2.2805028) {
                    var225 = -0.027078647;
                } else {
                    var225 = 0.009883778;
                }
            } else {
                var225 = 0.084901735;
            }
        } else {
            if (input[2] < 2.2805028) {
                if (input[9] < 0.038875952) {
                    var225 = -0.031980522;
                } else {
                    var225 = 0.081631966;
                }
            } else {
                var225 = 0.1873242;
            }
        }
    } else {
        if (input[7] < 1.3351437) {
            if (input[30] < 2.0403001) {
                var225 = 0.044597063;
            } else {
                var225 = -0.038271997;
            }
        } else {
            var225 = 0.22782668;
        }
    }
    float var226;
    if (input[12] < 2.680046) {
        if (input[10] < 1.2304215) {
            if (input[50] < 2.319292) {
                if (input[63] < 1.3080688) {
                    var226 = -0.013192967;
                } else {
                    var226 = -0.04211169;
                }
            } else {
                if (input[20] < -0.7048267) {
                    var226 = 0.16781548;
                } else {
                    var226 = -0.022505064;
                }
            }
        } else {
            if (input[2] < 2.2805028) {
                if (input[7] < 1.3351437) {
                    var226 = -0.03598023;
                } else {
                    var226 = 0.058178257;
                }
            } else {
                var226 = 0.14491373;
            }
        }
    } else {
        if (input[20] < 1.2871885) {
            if (input[61] < 0.7094756) {
                var226 = -0.036814764;
            } else {
                var226 = 0.06695403;
            }
        } else {
            var226 = 0.22124667;
        }
    }
    float var227;
    if (input[30] < 1.4984288) {
        if (input[10] < 1.1627265) {
            if (input[61] < 0.7094756) {
                var227 = -0.043474156;
            } else {
                if (input[20] < -0.7377159) {
                    var227 = 0.047110837;
                } else {
                    var227 = -0.019545102;
                }
            }
        } else {
            if (input[10] < 2.340422) {
                if (input[19] < 0.6214185) {
                    var227 = 0.0616072;
                } else {
                    var227 = 0.13810824;
                }
            } else {
                var227 = -0.004950983;
            }
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[19] < -0.6501264) {
                var227 = 0.10094914;
            } else {
                var227 = -0.04037539;
            }
        } else {
            var227 = 0.19189735;
        }
    }
    float var228;
    if (input[12] < 2.680046) {
        if (input[10] < 1.2304215) {
            if (input[38] < 7.5370054) {
                if (input[19] < -0.7295979) {
                    var228 = 0.0020773846;
                } else {
                    var228 = -0.03304102;
                }
            } else {
                var228 = 0.06923715;
            }
        } else {
            if (input[20] < 1.9025797) {
                if (input[64] < 1.1494536) {
                    var228 = 0.08951771;
                } else {
                    var228 = 0.018324723;
                }
            } else {
                var228 = -0.025372962;
            }
        }
    } else {
        if (input[20] < 1.0641359) {
            if (input[63] < 1.3080688) {
                var228 = 0.044424947;
            } else {
                var228 = -0.031125683;
            }
        } else {
            if (input[10] < -0.19348598) {
                var228 = 0.1710269;
            } else {
                var228 = 0.073955916;
            }
        }
    }
    float var229;
    if (input[61] < 0.7094756) {
        var229 = -0.042999487;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[19] < -0.7295979) {
                    var229 = 0.018920342;
                } else {
                    var229 = -0.033467334;
                }
            } else {
                if (input[9] < -0.6090566) {
                    var229 = -0.019547245;
                } else {
                    var229 = 0.15327802;
                }
            }
        } else {
            if (input[19] < -0.120316006) {
                var229 = -0.029144095;
            } else {
                var229 = 0.1400314;
            }
        }
    }
    float var230;
    if (input[61] < 0.7094756) {
        var230 = -0.042693485;
    } else {
        if (input[20] < 0.8606546) {
            if (input[20] < -0.7048267) {
                if (input[20] < -1.0654303) {
                    var230 = 0.010828096;
                } else {
                    var230 = 0.08896392;
                }
            } else {
                if (input[30] < -0.7278358) {
                    var230 = 0.021942856;
                } else {
                    var230 = -0.033620924;
                }
            }
        } else {
            if (input[3] < 2.4550867) {
                if (input[4] < 1.9806758) {
                    var230 = 0.12502488;
                } else {
                    var230 = -0.02391056;
                }
            } else {
                var230 = -0.036608305;
            }
        }
    }
    float var231;
    if (input[61] < 0.7094756) {
        var231 = -0.04241583;
    } else {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.7048267) {
                if (input[2] < 2.2805028) {
                    var231 = 0.01665217;
                } else {
                    var231 = 0.114135414;
                }
            } else {
                if (input[40] < 2.0634782) {
                    var231 = -0.02141945;
                } else {
                    var231 = 0.059815392;
                }
            }
        } else {
            if (input[20] < 2.1288567) {
                if (input[30] < 2.1392515) {
                    var231 = 0.114835404;
                } else {
                    var231 = 0.0012890598;
                }
            } else {
                var231 = -0.031200584;
            }
        }
    }
    float var232;
    if (input[12] < 2.680046) {
        if (input[10] < 1.1627265) {
            if (input[20] < -0.7048267) {
                if (input[27] < 1.6030349) {
                    var232 = -0.016633302;
                } else {
                    var232 = 0.062122826;
                }
            } else {
                if (input[17] < 1.98753) {
                    var232 = -0.04050296;
                } else {
                    var232 = -0.009386518;
                }
            }
        } else {
            if (input[20] < 1.6535993) {
                if (input[10] < 2.340422) {
                    var232 = 0.07513362;
                } else {
                    var232 = 0.024930667;
                }
            } else {
                var232 = -0.0006742856;
            }
        }
    } else {
        if (input[20] < 1.2871885) {
            if (input[10] < -0.009355413) {
                if (input[27] < 1.6030349) {
                    var232 = 0.066670656;
                } else {
                    var232 = 0.018692581;
                }
            } else {
                var232 = -0.027067129;
            }
        } else {
            var232 = 0.10826601;
        }
    }
    float var233;
    if (input[61] < 0.7094756) {
        var233 = -0.042493;
    } else {
        if (input[2] < 2.2805028) {
            if (input[30] < 1.5461757) {
                if (input[40] < -0.25073388) {
                    var233 = 0.004772499;
                } else {
                    var233 = -0.028479297;
                }
            } else {
                if (input[3] < 2.4550867) {
                    var233 = 0.090454035;
                } else {
                    var233 = -0.034214497;
                }
            }
        } else {
            if (input[64] < 1.1494536) {
                var233 = 0.111283064;
            } else {
                if (input[9] < -0.58313924) {
                    var233 = -0.037049923;
                } else {
                    var233 = 0.038767062;
                }
            }
        }
    }
    float var234;
    if (input[61] < 0.7094756) {
        var234 = -0.042225428;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[20] < -0.7048267) {
                    var234 = 0.021323306;
                } else {
                    var234 = -0.032470513;
                }
            } else {
                if (input[9] < -0.58313924) {
                    var234 = -0.016822549;
                } else {
                    var234 = 0.088193566;
                }
            }
        } else {
            if (input[20] < 0.14766693) {
                var234 = 0.009426664;
            } else {
                var234 = 0.097016014;
            }
        }
    }
    float var235;
    if (input[61] < 0.7094756) {
        var235 = -0.041202568;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[20] < -0.7048267) {
                    var235 = 0.02059124;
                } else {
                    var235 = -0.031961225;
                }
            } else {
                if (input[64] < 1.1494536) {
                    var235 = 0.0917458;
                } else {
                    var235 = -0.00908664;
                }
            }
        } else {
            if (input[19] < -0.06733497) {
                var235 = -0.006297877;
            } else {
                if (input[20] < 0.36630404) {
                    var235 = 0.034554962;
                } else {
                    var235 = 0.092459135;
                }
            }
        }
    }
    float var236;
    if (input[61] < 0.7094756) {
        var236 = -0.040987127;
    } else {
        if (input[4] < 1.9806758) {
            if (input[19] < 0.25055125) {
                if (input[18] < 2.026182) {
                    var236 = -0.007799349;
                } else {
                    var236 = 0.056373928;
                }
            } else {
                if (input[14] < 2.6593368) {
                    var236 = 0.06037319;
                } else {
                    var236 = -0.036187753;
                }
            }
        } else {
            var236 = -0.04067879;
        }
    }
    float var237;
    if (input[61] < 0.7094756) {
        var237 = -0.04077403;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[20] < -0.7048267) {
                    var237 = 0.014226773;
                } else {
                    var237 = -0.029997323;
                }
            } else {
                if (input[9] < -0.6090566) {
                    var237 = -0.018541833;
                } else {
                    var237 = 0.07949642;
                }
            }
        } else {
            if (input[19] < -0.09382549) {
                var237 = -0.02944623;
            } else {
                var237 = 0.0771545;
            }
        }
    }
    float var238;
    if (input[12] < 2.680046) {
        if (input[2] < 2.2805028) {
            if (input[19] < -0.7295979) {
                if (input[7] < 1.3351437) {
                    var238 = -0.032941144;
                } else {
                    var238 = 0.021598944;
                }
            } else {
                if (input[1] < 2.5803332) {
                    var238 = -0.038539566;
                } else {
                    var238 = -0.0032120256;
                }
            }
        } else {
            if (input[64] < 1.1494536) {
                if (input[63] < 1.3080688) {
                    var238 = 0.07251655;
                } else {
                    var238 = 0.0026047477;
                }
            } else {
                if (input[18] < 2.026182) {
                    var238 = -0.037609313;
                } else {
                    var238 = 0.039291926;
                }
            }
        }
    } else {
        if (input[10] < 0.009022939) {
            if (input[20] < 0.14766693) {
                var238 = 0.014403022;
            } else {
                var238 = 0.07738895;
            }
        } else {
            if (input[20] < 1.0424912) {
                var238 = -0.03088124;
            } else {
                var238 = 0.026853386;
            }
        }
    }
    float var239;
    if (input[61] < 0.7094756) {
        var239 = -0.041081086;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[20] < -0.7048267) {
                    var239 = 0.012674902;
                } else {
                    var239 = -0.030560333;
                }
            } else {
                if (input[9] < -0.58313924) {
                    var239 = -0.018724311;
                } else {
                    var239 = 0.060689673;
                }
            }
        } else {
            if (input[20] < 0.14766693) {
                var239 = 0.01465039;
            } else {
                var239 = 0.07247996;
            }
        }
    }
    float var240;
    if (input[61] < 0.7094756) {
        var240 = -0.039814822;
    } else {
        if (input[4] < 1.9806758) {
            if (input[3] < 2.4550867) {
                if (input[20] < 0.8606546) {
                    var240 = 0.012234101;
                } else {
                    var240 = 0.061927233;
                }
            } else {
                var240 = -0.038536154;
            }
        } else {
            var240 = -0.037788503;
        }
    }
    float var241;
    if (input[61] < 0.7094756) {
        var241 = -0.03967872;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[19] < -0.7295979) {
                    var241 = 0.013068151;
                } else {
                    var241 = -0.032274913;
                }
            } else {
                if (input[9] < -0.6608912) {
                    var241 = -0.032653958;
                } else {
                    var241 = 0.054021314;
                }
            }
        } else {
            if (input[19] < -0.120316006) {
                var241 = -0.030071039;
            } else {
                if (input[10] < 0.009022939) {
                    var241 = 0.06604475;
                } else {
                    var241 = 0.02751034;
                }
            }
        }
    }
    float var242;
    if (input[61] < 0.7094756) {
        var242 = -0.039404016;
    } else {
        if (input[30] < 1.3917234) {
            if (input[40] < -0.51862) {
                if (input[4] < 1.9806758) {
                    var242 = 0.025978966;
                } else {
                    var242 = -0.03347378;
                }
            } else {
                if (input[40] < 2.2363188) {
                    var242 = -0.02829008;
                } else {
                    var242 = 0.036853217;
                }
            }
        } else {
            if (input[14] < 2.6593368) {
                if (input[20] < -1.0085409) {
                    var242 = -0.003936249;
                } else {
                    var242 = 0.06578212;
                }
            } else {
                var242 = -0.011199228;
            }
        }
    }
    float var243;
    if (input[61] < 0.7094756) {
        var243 = -0.03910488;
    } else {
        if (input[12] < 2.680046) {
            if (input[64] < 1.1494536) {
                if (input[50] < 2.1641717) {
                    var243 = 0.007109506;
                } else {
                    var243 = 0.06915643;
                }
            } else {
                if (input[29] < 0.15603168) {
                    var243 = -0.03496175;
                } else {
                    var243 = 0.0021139563;
                }
            }
        } else {
            if (input[30] < 0.42862386) {
                if (input[30] < -0.42252287) {
                    var243 = 0.06671658;
                } else {
                    var243 = -0.025227346;
                }
            } else {
                var243 = 0.06021618;
            }
        }
    }
    float var244;
    if (input[30] < 1.4984288) {
        if (input[64] < 1.1494536) {
            if (input[2] < 2.2805028) {
                if (input[7] < 1.3351437) {
                    var244 = -0.030444905;
                } else {
                    var244 = 0.015200897;
                }
            } else {
                if (input[63] < 1.3080688) {
                    var244 = 0.05618539;
                } else {
                    var244 = 0.004469367;
                }
            }
        } else {
            if (input[20] < 1.2871885) {
                if (input[20] < -0.7377159) {
                    var244 = -0.00523326;
                } else {
                    var244 = -0.037504274;
                }
            } else {
                var244 = 0.022501742;
            }
        }
    } else {
        if (input[7] < 1.3351437) {
            if (input[1] < 2.5803332) {
                if (input[20] < 0.6693374) {
                    var244 = 0.006505323;
                } else {
                    var244 = -0.03357523;
                }
            } else {
                var244 = 0.053895593;
            }
        } else {
            if (input[19] < -0.7295979) {
                var244 = 0.084039785;
            } else {
                if (input[30] < 2.0642085) {
                    var244 = 0.051283702;
                } else {
                    var244 = 0.018467074;
                }
            }
        }
    }
    float var245;
    if (input[61] < 0.7094756) {
        var245 = -0.039485708;
    } else {
        if (input[12] < 2.680046) {
            if (input[10] < 1.2304215) {
                if (input[22] < 3.6998007) {
                    var245 = -0.0128994435;
                } else {
                    var245 = 0.051835086;
                }
            } else {
                if (input[9] < 0.038875952) {
                    var245 = 0.013236995;
                } else {
                    var245 = 0.05718095;
                }
            }
        } else {
            if (input[20] < 0.14766693) {
                var245 = 0.016210062;
            } else {
                var245 = 0.05722217;
            }
        }
    }
    float var246;
    if (input[4] < 1.9806758) {
        if (input[3] < 2.4550867) {
            if (input[30] < 1.5461757) {
                if (input[64] < 1.1494536) {
                    var246 = 0.023257473;
                } else {
                    var246 = -0.015863156;
                }
            } else {
                if (input[20] < 0.65230954) {
                    var246 = 0.07441328;
                } else {
                    var246 = 0.040457748;
                }
            }
        } else {
            var246 = -0.039334796;
        }
    } else {
        var246 = -0.03735588;
    }
    float var247;
    if (input[4] < 1.9806758) {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.7048267) {
                if (input[20] < -1.032974) {
                    var247 = 0.0011124244;
                } else {
                    var247 = 0.05525184;
                }
            } else {
                if (input[40] < 2.1916664) {
                    var247 = -0.019507552;
                } else {
                    var247 = 0.048723035;
                }
            }
        } else {
            if (input[20] < 1.9495414) {
                if (input[63] < 1.3080688) {
                    var247 = 0.05925381;
                } else {
                    var247 = 0.013471667;
                }
            } else {
                var247 = -0.01537895;
            }
        }
    } else {
        var247 = -0.03935959;
    }
    float var248;
    if (input[61] < 0.7094756) {
        var248 = -0.039190173;
    } else {
        if (input[40] < 2.2363188) {
            if (input[9] < -0.6608912) {
                if (input[1] < 2.5803332) {
                    var248 = -0.031088147;
                } else {
                    var248 = 0.013774979;
                }
            } else {
                if (input[4] < 1.9806758) {
                    var248 = 0.018664107;
                } else {
                    var248 = -0.036888786;
                }
            }
        } else {
            if (input[10] < -0.0065635364) {
                if (input[9] < -0.73864305) {
                    var248 = 0.100321844;
                } else {
                    var248 = 0.043114804;
                }
            } else {
                var248 = -0.00450606;
            }
        }
    }
    float var249;
    if (input[61] < 0.7094756) {
        var249 = -0.038901716;
    } else {
        if (input[4] < 1.9806758) {
            if (input[13] < 2.4720662) {
                if (input[3] < 2.4550867) {
                    var249 = 0.022611637;
                } else {
                    var249 = -0.035664983;
                }
            } else {
                var249 = -0.032702114;
            }
        } else {
            var249 = -0.03697844;
        }
    }
    float var250;
    if (input[61] < 0.7094756) {
        var250 = -0.0387448;
    } else {
        if (input[12] < 2.680046) {
            if (input[2] < 2.2805028) {
                if (input[19] < -0.7295979) {
                    var250 = 0.009239182;
                } else {
                    var250 = -0.03279001;
                }
            } else {
                if (input[9] < -0.6090566) {
                    var250 = -0.027322428;
                } else {
                    var250 = 0.04830673;
                }
            }
        } else {
            if (input[19] < -0.06733497) {
                var250 = -0.00566677;
            } else {
                if (input[10] < 0.009022939) {
                    var250 = 0.056082115;
                } else {
                    var250 = 0.016311808;
                }
            }
        }
    }
    float var251;
    if (input[20] < 1.2303115) {
        if (input[4] < 1.9806758) {
            if (input[30] < 1.822984) {
                if (input[64] < 1.1494536) {
                    var251 = 0.0079323845;
                } else {
                    var251 = -0.020988807;
                }
            } else {
                var251 = 0.05070655;
            }
        } else {
            var251 = -0.03915241;
        }
    } else {
        if (input[20] < 1.9758266) {
            if (input[9] < -0.6349739) {
                var251 = 0.008781124;
            } else {
                var251 = 0.04982574;
            }
        } else {
            var251 = -0.022111213;
        }
    }
    float var252;
    if (input[61] < 0.7094756) {
        var252 = -0.03834075;
    } else {
        if (input[20] < 1.2303115) {
            if (input[20] < -0.7048267) {
                if (input[2] < 2.2805028) {
                    var252 = 0.0050593815;
                } else {
                    var252 = 0.04929616;
                }
            } else {
                if (input[40] < 2.2363188) {
                    var252 = -0.020110952;
                } else {
                    var252 = 0.060566675;
                }
            }
        } else {
            if (input[20] < 2.1288567) {
                if (input[9] < -0.6608912) {
                    var252 = 0.019163156;
                } else {
                    var252 = 0.050976314;
                }
            } else {
                var252 = -0.023453834;
            }
        }
    }
    float var253;
    if (input[61] < 0.7094756) {
        var253 = -0.037990768;
    } else {
        if (input[2] < 2.2805028) {
            if (input[12] < 2.680046) {
                if (input[19] < -0.7295979) {
                    var253 = 0.009753302;
                } else {
                    var253 = -0.028468296;
                }
            } else {
                if (input[19] < 0.1710797) {
                    var253 = -0.0041622547;
                } else {
                    var253 = 0.044389684;
                }
            }
        } else {
            if (input[9] < -0.6608912) {
                var253 = -0.025046507;
            } else {
                if (input[64] < 1.1494536) {
                    var253 = 0.05903943;
                } else {
                    var253 = 0.010517839;
                }
            }
        }
    }
    float var254;
    if (input[61] < 0.7094756) {
        var254 = -0.036487047;
    } else {
        if (input[22] < 3.6998007) {
            if (input[20] < 0.8606546) {
                if (input[20] < -0.7048267) {
                    var254 = 0.012917457;
                } else {
                    var254 = -0.024964122;
                }
            } else {
                if (input[19] < 0.22406073) {
                    var254 = -0.009946625;
                } else {
                    var254 = 0.0364036;
                }
            }
        } else {
            var254 = 0.06494382;
        }
    }
    float var255;
    if (input[61] < 0.7094756) {
        var255 = -0.03622732;
    } else {
        if (input[19] < 0.40949434) {
            if (input[20] < -0.7048267) {
                if (input[30] < -0.45314145) {
                    var255 = -0.00990122;
                } else {
                    var255 = 0.026176449;
                }
            } else {
                if (input[40] < 2.0634782) {
                    var255 = -0.03198289;
                } else {
                    var255 = 0.02747666;
                }
            }
        } else {
            if (input[64] < 1.1494536) {
                if (input[20] < 0.14441998) {
                    var255 = 0.008799035;
                } else {
                    var255 = 0.054669507;
                }
            } else {
                if (input[20] < 1.2303115) {
                    var255 = -0.02133387;
                } else {
                    var255 = 0.032833047;
                }
            }
        }
    }
    float var256;
    if (input[20] < 1.2303115) {
        if (input[40] < 2.2363188) {
            if (input[40] < -0.2836236) {
                if (input[40] < -0.5833618) {
                    var256 = -0.0023229255;
                } else {
                    var256 = 0.058428094;
                }
            } else {
                if (input[2] < 2.2805028) {
                    var256 = -0.03712015;
                } else {
                    var256 = -0.0012879331;
                }
            }
        } else {
            var256 = 0.040461406;
        }
    } else {
        if (input[12] < 2.680046) {
            if (input[19] < 0.6214185) {
                var256 = -0.03470112;
            } else {
                var256 = 0.043470945;
            }
        } else {
            var256 = 0.04630244;
        }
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
