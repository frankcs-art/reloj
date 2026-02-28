#include "WatchFace.h"
#include <ctype.h>

WatchFace::WatchFace() : tft(TFT_eSPI()) {
    // Default configuration (Galaxy Theme)
    config.bgColor = 0x0845;      // #0F0C29
    config.accentColor1 = 0x069F; // #00D2FF
    config.accentColor2 = 0x9A97; // #9D50BB
    config.textColor = 0xFFFF;    // White
    config.showSteps = true;
    config.showBPM = true;
    config.is24h = true;

    // Optimized: Initialize state tracking variables
    last_ss = -1;
    forceRedraw = true;
}

void WatchFace::init() {
    tft.init();
    tft.setRotation(0);
    tft.fillScreen(config.bgColor);

    // Optimized: Pre-calculate colors once during initialization
    updateCachedColors();
}

void WatchFace::updateCachedColors() {
    // Optimized: alphaBlend is expensive. Pre-calculating these saves CPU every frame.
    glowColor = tft.alphaBlend(128, config.accentColor1, config.bgColor);
    ringBgColor = tft.alphaBlend(32, 0xFFFF, config.bgColor);
}

void WatchFace::updateConfig(String json) {
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, json);

    if (error) {
        Serial.print("deserializeJson() failed: ");
        Serial.println(error.f_str());
        return;
    }

    // SECURITY: Ensure the root is an object to prevent unexpected behavior with non-object JSON
    if (!doc.is<JsonObject>()) {
        Serial.println("Warning: Received JSON is not an object");
        return;
    }

    bool bgChanged = false;
    if (doc.containsKey("bgColor")) {
        uint16_t newBg = hexTo565(doc["bgColor"], config.bgColor);
        if (newBg != config.bgColor) {
            config.bgColor = newBg;
            bgChanged = true;
        }
    }

    if (doc.containsKey("accentColor1")) config.accentColor1 = hexTo565(doc["accentColor1"], config.accentColor1);
    if (doc.containsKey("accentColor2")) config.accentColor2 = hexTo565(doc["accentColor2"], config.accentColor2);
    if (doc.containsKey("textColor")) config.textColor = hexTo565(doc["textColor"], config.textColor);
    if (doc.containsKey("showSteps")) config.showSteps = doc["showSteps"];
    if (doc.containsKey("showBPM")) config.showBPM = doc["showBPM"];
    if (doc.containsKey("is24h")) config.is24h = doc["is24h"];

    // Optimized: Synchronize pre-calculated colors and force a redraw
    updateCachedColors();
    forceRedraw = true;

    // Redraw background only if it changed to prevent UI-based DoS and flickering
    if (bgChanged) {
        tft.fillScreen(config.bgColor);
    }
}

void WatchFace::updateTime() {
    // Simulate time progression using millis()
    unsigned long now = millis();
    ss = (now / 1000) % 60;
    mm = (now / 60000) % 60;
    hh = (now / 3600000) % 24;

    dayStr = "SÁB";
    dateStr = "ENE 31";
}

void WatchFace::render() {
    // Optimized: Speed is a feature. Skip rendering if the time hasn't changed
    // (at the second level) and no redraw is forced. This significantly reduces
    // SPI bus traffic and power consumption.
    if (ss == last_ss && !forceRedraw) {
        delay(20); // Faster loop for responsiveness but low CPU usage
        return;
    }

    // 1. Draw Background Glow (Simplified)
    drawGlow();

    // 2. Draw Progress Rings
    drawProgressRings();

    // 3. Draw Date and Time
    drawTime();

    // 4. Draw Stats (Steps & BPM)
    drawStats();

    // Reset state tracking
    last_ss = ss;
    forceRedraw = false;

    delay(20); // Optimized: Reduced delay for more responsive UI updates
}

void WatchFace::drawGlow() {
    // Optimized: Use pre-calculated color to avoid expensive alphaBlend calls in every frame.
    tft.drawCircle(120, 120, 110, glowColor);
}

void WatchFace::drawProgressRings() {
    int centerX = 120;
    int centerY = 120;

    // Outer Ring (e.g., Steps)
    // Optimized: Use cached ringBgColor
    tft.drawCircle(centerX, centerY, 100, ringBgColor);

    // Draw progress part (mocking 75% progress)
    tft.drawCircle(centerX, centerY, 101, config.accentColor1);

    // Inner Ring (e.g., Battery)
    // Optimized: Use cached ringBgColor
    tft.drawCircle(centerX, centerY, 90, ringBgColor);
    tft.drawCircle(centerX, centerY, 91, config.accentColor2);
}

void WatchFace::drawTime() {
    tft.setTextColor(config.textColor, config.bgColor);
    tft.setTextDatum(MC_DATUM); // Middle Center

    // Draw Date
    String fullDate = dayStr + ", " + dateStr;
    tft.setTextSize(1);
    tft.drawString(fullDate, 120, 70);

    // Draw Main Time
    char timeBuf[10];
    if (config.is24h) {
        // SECURITY: Use snprintf to prevent buffer overflows
        snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", hh, mm);
    } else {
        int h12 = hh % 12;
        if (h12 == 0) h12 = 12;
        snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d", h12, mm);
    }

    tft.setTextSize(4);
    tft.drawString(timeBuf, 110, 120);

    // Draw Seconds
    tft.setTextSize(2);
    tft.setTextColor(config.accentColor1, config.bgColor);
    char secBuf[3];
    // SECURITY: Use snprintf to prevent buffer overflows
    snprintf(secBuf, sizeof(secBuf), "%02d", ss);
    tft.drawString(secBuf, 175, 130);
}

void WatchFace::drawStats() {
    if (!config.showSteps && !config.showBPM) return;

    tft.setTextSize(1);
    tft.setTextDatum(MC_DATUM);

    if (config.showSteps) {
        tft.setTextColor(config.accentColor1, config.bgColor);
        tft.drawString("8.2k", 90, 170);
        tft.setTextColor(0x7BEF, config.bgColor); // Gray
        tft.drawString("STEPS", 90, 185);
    }

    if (config.showBPM) {
        tft.setTextColor(0xF800, config.bgColor); // Red-ish
        tft.drawString("85", 150, 170);
        tft.setTextColor(0x7BEF, config.bgColor); // Gray
        tft.drawString("BPM", 150, 185);
    }
}

uint16_t WatchFace::hexTo565(const char* hex, uint16_t defaultColor) {
    // SECURITY: Validate input to prevent null pointer dereference
    if (hex == nullptr) return defaultColor;

    if (hex[0] == '#') hex++;

    // SECURITY: Robust validation of hex string length and characters
    // Only update if we have a valid 6-digit hex string
    if (strlen(hex) != 6) return defaultColor;

    for (int i = 0; i < 6; i++) {
        if (!isxdigit((unsigned char)hex[i])) return defaultColor;
    }

    uint32_t rgb = strtoul(hex, nullptr, 16);
    uint8_t r = (rgb >> 16) & 0xFF;
    uint8_t g = (rgb >> 8) & 0xFF;
    uint8_t b = rgb & 0xFF;
    return tft.color565(r, g, b);
}
