/*
 * 93
 * hdev_audio.h — the house audio contract, RT5691 seat.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 *
 * THE SEAT, as the tree documents it (a14x DTS; sound/soc):
 *   - Codec: Realtek RT5691 (node compatible "realtek,rt5691";
 *     driver sound/soc/codecs/rt5691.c), machine seat
 *     "samsung,exynos8535-rt5691" over the Samsung ABOX audio
 *     subsystem.
 *   - Companion seats in the family's board files: the Awinic
 *     AW882xx smart PA ("awinic,aw882xx_smartpa"); the Cirrus
 *     CS35L41 stands in the tree (sound/soc/codecs/cs35l41*) —
 *     its board seat in this family is NOT DETERMINED BY TREE
 *     at the a14x r04 coordinate.
 * MECHANISM: this module holds the configuration contract —
 *   DAI parameter validation and the bias state law — in a
 *   shadow state. Configuration is judged here; issuance is not
 *   this module's.
 * DOCTRINE: the codec's register map was not extracted in this
 *   strike's record. Register issuance is therefore the named
 *   empty seat (hdev_audio_commit), exactly as the HVK core
 *   refuses its unimplemented surface. What is seated is the
 *   contract every configuration must satisfy before any
 *   executor may carry it.
 * TIER: DESIGN/SIM — validated in simulation only, Plate III.
 */

#ifndef HDEV_AUDIO_H
#define HDEV_AUDIO_H

#include "hdev_bus.h"

/* Bias law, the ASoC shape: OFF -> STANDBY -> PREPARE -> ON,
 * and only ever one step at a time. */
enum hdev_audio_bias {
    HDEV_AUDIO_OFF = 0,
    HDEV_AUDIO_STANDBY,
    HDEV_AUDIO_PREPARE,
    HDEV_AUDIO_ON
};

enum hdev_audio_format {
    HDEV_AUDIO_FMT_I2S = 0,
    HDEV_AUDIO_FMT_LEFT_J,
    HDEV_AUDIO_FMT_RIGHT_J,
    HDEV_AUDIO_FMT_DSP_A,
    HDEV_AUDIO_FMT_DSP_B
};

typedef struct {
    unsigned rate;          /* samples per second              */
    int format;             /* enum hdev_audio_format          */
    int bit_depth;          /* 16, 20, 24, or 32               */
    int channels;           /* 1 or 2 at this codec seat       */
} hdev_audio_dai;

typedef struct {
    enum hdev_audio_bias bias;
    hdev_audio_dai dai;
    int dai_valid;
    int jack_inserted;      /* the contract's jack state       */
} hdev_audio;

/* Validate and hold a DAI configuration. The rate set is the
 * contract's: the standard audio rates the codec class serves;
 * a rate outside the set is an argument error, not a rounding. */
int hdev_audio_set_dai(hdev_audio *a, const hdev_audio_dai *dai);

/* Walk the bias law one step. A leap (OFF -> ON) is refused. */
int hdev_audio_set_bias(hdev_audio *a, enum hdev_audio_bias to);

/* The empty seat: carry the shadow state to the part. The
 * register map is the REAL lane's extraction; refused here. */
int hdev_audio_commit(hdev_audio *a, const hdev_bus *bus);

#endif /* HDEV_AUDIO_H */

/* 93 — Live, Love, and let Love, Live. */
