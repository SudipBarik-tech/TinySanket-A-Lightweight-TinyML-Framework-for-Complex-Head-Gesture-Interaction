// ==============================================================================
// inference_engine.h - TCA-GBM Classifier Inference Engine for ESP32-S3
// ==============================================================================
// Normalizes raw features using scaler parameters, evaluates single-precision
// XGBoost tree model score(), checks confidence thresholds, and formats output.
// ==============================================================================

#ifndef INFERENCE_ENGINE_H
#define INFERENCE_ENGINE_H

#include <stdint.h>
#include <math.h>
#include "scaler_params.h"
#include "class_names.h"
#include "xgb_model_K59.h"

class TCAInferenceEngine {
public:
    static int predict(const float* raw_features, float* out_confidence, float out_probs[N_CLASSES]) {
        // 1. Feature normalization: (x - mean) / scale
        float scaled_features[NUM_FEATURES_K59];
        for (int i = 0; i < NUM_FEATURES_K59; i++) {
            scaled_features[i] = (raw_features[i] - SCALER_MEANS_K59[i]) / (SCALER_SCALES_K59[i] + 1e-6f);
        }

        // 2. Evaluate XGBoost C model
        score(scaled_features, out_probs);

        // 3. Argmax and confidence
        int best_idx = 0;
        float max_p = out_probs[0];
        for (int i = 1; i < N_CLASSES; i++) {
            if (out_probs[i] > max_p) {
                max_p = out_probs[i];
                best_idx = i;
            }
        }

        if (out_confidence != NULL) {
            *out_confidence = max_p;
        }

        return best_idx;
    }

    static const char* getClassName(int class_idx) {
        if (class_idx >= 0 && class_idx < N_CLASSES) {
            return CLASS_NAMES[class_idx];
        }
        return "UNKNOWN";
    }
};

#endif // INFERENCE_ENGINE_H
