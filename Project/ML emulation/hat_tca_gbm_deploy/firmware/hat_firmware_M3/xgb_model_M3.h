#ifndef XGB_MODEL_M3_H
#define XGB_MODEL_M3_H

#define NUM_FEATURES 65
#define NUM_CLASSES 8
#define N_CLASSES 8

#ifdef __cplusplus
extern "C" {
#endif

void score(float * input, float * output);

#ifdef __cplusplus
}
#endif

#endif // XGB_MODEL_M3_H
