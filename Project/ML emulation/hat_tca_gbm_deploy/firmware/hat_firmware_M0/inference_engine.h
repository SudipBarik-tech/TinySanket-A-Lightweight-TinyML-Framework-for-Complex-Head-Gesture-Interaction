// ==============================================================================
// inference_engine.h - Classifier Inference Engine for Ablation M0 (ESP32-S3)
// ==============================================================================
#ifndef INFERENCE_ENGINE_H
#define INFERENCE_ENGINE_H

#include <stdint.h>
#include <math.h>
#include "scaler_params.h"
#include "class_names.h"
#include "xgb_model_M0.h"

class TCAInferenceEngine {
public:
    static int predict(const float* raw_features, float* out_confidence, float out_probs[N_CLASSES]) {
        float scaled_features[62];
        for (int i = 0; i < 62; i++) {
            scaled_features[i] = (raw_features[i] - SCALER_MEANS[i]) / (SCALER_SCALES[i] + 1e-6f);
        }

        // Evaluate single-precision XGBoost model
        score(scaled_features, out_probs);

        // Find argmax prediction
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
