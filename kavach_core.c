#include <stdint.h>
#include <stddef.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

#ifdef _WIN32
#define KZ_EXPORT __declspec(dllexport)
#else
#define KZ_EXPORT
#endif

/* 1. Constant-time memory comparison (anti-timing attack) */
KZ_EXPORT int kz_constant_time_eq(const uint8_t *a, const uint8_t *b, size_t len) {
    if (!a || !b) return 0;
    uint8_t diff = 0;
    for (size_t i = 0; i < len; i++) {
        diff |= (uint8_t)(a[i] ^ b[i]);
    }
    return diff == 0 ? 1 : 0;
}

/* 2. Fast Shannon entropy (0.0 - 8.0 bits/byte) for ransomware/encrypted payload detection */
KZ_EXPORT double kz_shannon_entropy(const uint8_t *buf, size_t len) {
    if (!buf || len == 0) return 0.0;
    size_t freq[256] = {0};
    for (size_t i = 0; i < len; i++) {
        freq[buf[i]]++;
    }
    double entropy = 0.0;
    double dlen = (double)len;
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            double p = (double)freq[i] / dlen;
            entropy -= p * log2(p);
        }
    }
    return entropy;
}

/* 3. FNV-1a 64-bit ultra-fast hardware-free fingerprint hash */
KZ_EXPORT uint64_t kz_fnv1a64(const uint8_t *buf, size_t len) {
    uint64_t hash = 14695981039346656037ULL;
    if (!buf) return hash;
    for (size_t i = 0; i < len; i++) {
        hash ^= (uint64_t)buf[i];
        hash *= 1099511628211ULL;
    }
    return hash;
}

/* Helper: case-insensitive substring match */
static int kz_contains_ci(const char *hay, const char *needle) {
    if (!hay || !needle || !*needle) return 0;
    size_t nlen = strlen(needle);
    for (const char *p = hay; *p; p++) {
        size_t i = 0;
        while (i < nlen && p[i] && tolower((unsigned char)p[i]) == tolower((unsigned char)needle[i])) {
            i++;
        }
        if (i == nlen) return 1;
    }
    return 0;
}

/* 4. Fast multi-signal scam & digital-arrest risk scorer (0-100) */
KZ_EXPORT int kz_scam_risk_c_score(const char *text) {
    if (!text) return 0;
    int score = 0;
    if (kz_contains_ci(text, "digital arrest")) score += 45;
    if (kz_contains_ci(text, "cbi") || kz_contains_ci(text, "ed officer") || kz_contains_ci(text, "cyber crime")) score += 22;
    if (kz_contains_ci(text, "warrant") || kz_contains_ci(text, "police") || kz_contains_ci(text, "customs")) score += 18;
    if (kz_contains_ci(text, "safe account") || kz_contains_ci(text, "transfer now") || kz_contains_ci(text, "transfer money")) score += 28;
    if (kz_contains_ci(text, "otp") || kz_contains_ci(text, "kyc") || kz_contains_ci(text, "pin")) score += 20;
    if (kz_contains_ci(text, "stay on call") || kz_contains_ci(text, "do not disconnect") || kz_contains_ci(text, "video call")) score += 24;
    if (kz_contains_ci(text, "urgent") || kz_contains_ci(text, "blocked") || kz_contains_ci(text, "suspended")) score += 14;
    if (kz_contains_ci(text, ".apk") || kz_contains_ci(text, "screen share") || kz_contains_ci(text, "anydesk")) score += 30;
    if (score > 100) score = 100;
    return score;
}

/* 5. Lookalike / typosquatting similarity (0-100) via bounded Levenshtein distance */
KZ_EXPORT int kz_levenshtein_similarity(const char *a, const char *b) {
    if (!a || !b) return 0;
    size_t la = strlen(a);
    size_t lb = strlen(b);
    if (la == 0 && lb == 0) return 100;
    if (la > 64) la = 64;
    if (lb > 64) lb = 64;

    int prev[65];
    int curr[65];
    for (size_t j = 0; j <= lb; j++) prev[j] = (int)j;

    for (size_t i = 1; i <= la; i++) {
        curr[0] = (int)i;
        for (size_t j = 1; j <= lb; j++) {
            int ca = tolower((unsigned char)a[i - 1]);
            int cb = tolower((unsigned char)b[j - 1]);
            int cost = (ca == cb) ? 0 : 1;
            int del = prev[j] + 1;
            int ins = curr[j - 1] + 1;
            int sub = prev[j - 1] + cost;
            int m = del < ins ? del : ins;
            curr[j] = m < sub ? m : sub;
        }
        memcpy(prev, curr, (lb + 1) * sizeof(int));
    }

    size_t max_len = la > lb ? la : lb;
    int dist = prev[lb];
    int sim = (int)(((double)(max_len - (size_t)dist) / (double)max_len) * 100.0 + 0.5);
    if (sim < 0) sim = 0;
    if (sim > 100) sim = 100;
    return sim;
}

/* 6. Fast Luhn checksum & fake payment-number validator (1 = valid, 0 = invalid) */
KZ_EXPORT int kz_upi_luhn_checksum(const char *digits) {
    if (!digits) return 0;
    size_t len = strlen(digits);
    int sum = 0;
    int alt = 0;
    int count = 0;
    for (size_t i = len; i > 0; i--) {
        unsigned char ch = (unsigned char)digits[i - 1];
        if (ch == ' ' || ch == '-') continue;
        if (!isdigit(ch)) return 0;
        int d = ch - '0';
        if (alt) {
            d *= 2;
            if (d > 9) d -= 9;
        }
        sum += d;
        alt = !alt;
        count++;
    }
    if (count < 8 || count > 19) return 0;
    return (sum % 10 == 0) ? 1 : 0;
}