#pragma once

#include <JuceHeader.h>

//==============================================================================
/**
    Shared brand tokens for the Thurman Plate plugin GUI.
    Keep the marketing site in sync with docs/BRAND.md (same hex values + names).
*/
namespace ThurmanBrand
{
    // --- Identity copy ----------------------------------------------------------
    inline constexpr const char* productName     = "Thurman Plate";
    inline constexpr const char* productLockup   = "THURMAN PLATE";
    inline constexpr const char* tagline         = "Texas BBQ Character Plate";
    inline constexpr const char* shortPitch      = "Smoke. Sizzle. Sauce.";
    inline constexpr const char* manufacturer    = "Tas";

    // --- Core palette (charcoal pit / burnt orange / wood) -----------------------
    inline juce::Colour pitBlack()     { return juce::Colour (0xff12100e); }
    inline juce::Colour charcoal()     { return juce::Colour (0xff1e1a17); }
    inline juce::Colour ashBoard()     { return juce::Colour (0xff2a2420); }
    inline juce::Colour wood()         { return juce::Colour (0xff5c4030); }
    inline juce::Colour woodLight()    { return juce::Colour (0xff7a5640); }
    inline juce::Colour burntOrange()  { return juce::Colour (0xffc45c26); }
    inline juce::Colour ember()        { return juce::Colour (0xffe07838); }
    inline juce::Colour cream()        { return juce::Colour (0xffe8dcc8); }
    inline juce::Colour creamDim()     { return juce::Colour (0xffbba890); }
    inline juce::Colour ash()          { return juce::Colour (0xff8a7a6a); }
    inline juce::Colour bark()         { return juce::Colour (0xff3a2e24); }

    // Section accents
    inline juce::Colour sectionTime()  { return juce::Colour (0xffa89070); } // predelay / decay
    inline juce::Colour sectionFire()  { return burntOrange(); }             // smoke / sizzle
    inline juce::Colour sectionFinish(){ return juce::Colour (0xffd4a574); } // sauce / mix
}
