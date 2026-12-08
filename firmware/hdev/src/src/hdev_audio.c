/*
 * 93
 * hdev_audio.c — the audio contract law, implemented.
 *
 * Authorship attributed exclusively to Johnathan 'Qasparr' Monroe
 * (Greek, -ARR, All Rights Reserved, Without Prejudice)
 * Sol in Sagittarius, dies Lunae, Moon 10 / Day 11 of 28, Anno V:xii e.n.
 * Method of Science, Aim of Religion — Scientific Illuminism.
 */

#include "hdev_audio.h"

static int rate_known(unsigned r)
{
    static const unsigned rates[] = {
        8000, 11025, 12000, 16000, 22050, 24000, 32000,
        44100, 48000, 88200, 96000, 176400, 192000
    };
    size_t i;
    for (i = 0; i < sizeof rates / sizeof rates[0]; i++)
        if (rates[i] == r) return 1;
    return 0;
}

int hdev_audio_set_dai(hdev_audio *a, const hdev_audio_dai *dai)
{
    if (!a || !dai) return HDEV_ERR_ARG;
    if (!rate_known(dai->rate)) return HDEV_ERR_ARG;
    if (dai->format < HDEV_AUDIO_FMT_I2S ||
        dai->format > HDEV_AUDIO_FMT_DSP_B) return HDEV_ERR_ARG;
    if (dai->bit_depth != 16 && dai->bit_depth != 20 &&
        dai->bit_depth != 24 && dai->bit_depth != 32)
        return HDEV_ERR_ARG;
    if (dai->channels < 1 || dai->channels > 2) return HDEV_ERR_ARG;
    /* A live stream does not change its shape mid-flight: the
     * DAI may be re-set only below ON. */
    if (a->bias == HDEV_AUDIO_ON) return HDEV_ERR_STATE;
    a->dai = *dai;
    a->dai_valid = 1;
    return HDEV_OK;
}

int hdev_audio_set_bias(hdev_audio *a, enum hdev_audio_bias to)
{
    int d;
    if (!a) return HDEV_ERR_ARG;
    if (to < HDEV_AUDIO_OFF || to > HDEV_AUDIO_ON)
        return HDEV_ERR_ARG;
    d = (int)to - (int)a->bias;
    if (d != 1 && d != -1) return HDEV_ERR_STATE;
    /* ON requires a held configuration to carry. */
    if (to == HDEV_AUDIO_ON && !a->dai_valid) return HDEV_ERR_STATE;
    a->bias = to;
    return HDEV_OK;
}

int hdev_audio_commit(hdev_audio *a, const hdev_bus *bus)
{
    (void)bus;
    if (!a) return HDEV_ERR_ARG;
    if (!a->dai_valid) return HDEV_ERR_STATE;
    /* The empty seat: the RT5691 register map was not extracted
     * in this strike's record, so no register is written here
     * and the refusal says why. */
    return HDEV_ERR_NO_EXECUTOR;
}

/* 93 — Live, Love, and let Love, Live. */
