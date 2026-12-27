#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <GoldHEN/Common.h>
#include "plugin_common.h"
#include "rb4/gemsmasher.h"

// Custom gem colors from RBVREnhanced, updated to set gems individually instead of all at once
// Sustain color is controled via dta with a manual binary change to the tail shader

void fix_blue_smasher(float* r, float* g, float* b) {
    float max = *r;
    if (*g > max) max = *g;
    if (*b > max) max = *b;
    if (max == 0.0f) return;
    //makes the highest color 0.5, which seems the brightest the blue smasher can do
    float scale = 0.5f / max;

    *r *= scale;
    *g *= scale;
    *b *= scale;
    return;
}

bool(*UpdateColors)(RBGemSmasherCom* thiscom);

HOOK_INIT(UpdateColors);

bool UpdateColors_hook(RBGemSmasherCom* thiscom) {
    bool enabled = (get_plugin_var("gemcolors") != 0);
    int red = (int)(thiscom->mColor.r * 255);
    //int green = (int)(thiscom->mColor.g * 255);
    //int blue = (int)(thiscom->mColor.b * 255);
    if (enabled) {
        //final_printf("Smasher color detected!\n");
        //final_printf("R: %d\n", red);
        //final_printf("G: %d\n", green);
        //final_printf("B: %d\n", blue);

        //green
        if (red == 33) {
            thiscom->mColor.r = (float)get_plugin_var("gemcolgr") / 255;
            thiscom->mColor.g = (float)get_plugin_var("gemcolgg") / 255;
            thiscom->mColor.b = (float)get_plugin_var("gemcolgb") / 255;
            thiscom->mColor.a = 1.0;
        }
        //red
        if (red == 228) {
            thiscom->mColor.r = (float)get_plugin_var("gemcolrr") / 255;
            thiscom->mColor.g = (float)get_plugin_var("gemcolrg") / 255;
            thiscom->mColor.b = (float)get_plugin_var("gemcolrb") / 255;
            thiscom->mColor.a = 1.0;
        }
        //yellow
        if (red == 201) {
            thiscom->mColor.r = (float)get_plugin_var("gemcolyr") / 255;
            thiscom->mColor.g = (float)get_plugin_var("gemcolyg") / 255;
            thiscom->mColor.b = (float)get_plugin_var("gemcolyb") / 255;
            thiscom->mColor.a = 1.0;
        }
        //blue
        if (red == 2) {
            thiscom->mColor.r = (float)get_plugin_var("gemcolbr") / 255;
            thiscom->mColor.g = (float)get_plugin_var("gemcolbg") / 255;
            thiscom->mColor.b = (float)get_plugin_var("gemcolbb") / 255;
            thiscom->mColor.a = 1.0;
        }
        //orange
        if (red == 190) {
            thiscom->mColor.r = (float)get_plugin_var("gemcolor") / 255;
            thiscom->mColor.g = (float)get_plugin_var("gemcolog") / 255;
            thiscom->mColor.b = (float)get_plugin_var("gemcolob") / 255;
            thiscom->mColor.a = 1.0;
        }
    }
    if (red == 2) //its better to fix the blue smasher color here to avoid color conflicts
        fix_blue_smasher(&thiscom->mColor.r, &thiscom->mColor.g, &thiscom->mColor.b);
    return HOOK_CONTINUE(UpdateColors, bool(*)(RBGemSmasherCom*), thiscom);
}

bool (*DoSetColor)(void* component, void* proppath, void* propinfo, Color* color, Color* toset, bool param_6);

HOOK_INIT(DoSetColor);

bool DoSetColor_hook(void* component, void* proppath, void* propinfo, Color* color, Color* toset, bool param_6) {
    bool insong = (get_plugin_var("insong") != 0);
    bool enabled = (get_plugin_var("gemcolors") != 0);
    if (!insong)
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, toset, param_6);
    if (!enabled)
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, toset, param_6);

    int red = (int)(toset->r * 255);
    int green = (int)(toset->g * 255);
    int blue = (int)(toset->b * 255);

    //if (color == NULL) {
    //    final_printf("Gem Color detected\n");
    //    final_printf("R: %d\n", red);
    //    final_printf("G: %d\n", green);
    //    final_printf("B: %d\n", blue);
    //}

    Color newcolorg;
    Color newcolorr;
    Color newcolory;
    Color newcolorb;
    Color newcoloro;
    Color newcolorod;

    //none
    if (
        ((red != 33) && (green != 93) && (blue != 1)) &&   //green
        ((red != 228) && (green != 4) && (blue != 8)) &&   //red
        ((red != 201) && (green != 164) && (blue != 8)) && //yellow
        ((red != 2) && (green != 82) && (blue != 139)) &&  //blue
        ((red != 190) && (green != 47) && (blue != 4)) &&  //orange

        ((red != 61) && (green != 134) && (blue != 0)) && //green
        ((red != 228) && (green != 1) && (blue != 1)) &&  //red
        ((red != 1) && (green != 53) && (blue != 107)) && //blue
        ((red != 207) && (green != 38) && (blue != 1)) && //orange

        ((red != 193) && (green != 176) && (blue != 147)) //OD
       )
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, toset, param_6);
    //smasher (already set colors, dont set again)
    if ((color != NULL) &&
        ((red == get_plugin_var("gemcolgr")) && (green == get_plugin_var("gemcolgg")) && (blue == get_plugin_var("gemcolgb"))) ||   //green
        ((red == get_plugin_var("gemcolrr")) && (green == get_plugin_var("gemcolrg")) && (blue == get_plugin_var("gemcolrb"))) ||   //red
        ((red == get_plugin_var("gemcolyr")) && (green == get_plugin_var("gemcolyg")) && (blue == get_plugin_var("gemcolyb"))) || //yellow
        ((red == get_plugin_var("gemcolbr")) && (green == get_plugin_var("gemcolbg")) && (blue == get_plugin_var("gemcolbb"))) || //blue
        ((red == get_plugin_var("gemcolor")) && (green == get_plugin_var("gemcolog")) && (blue == get_plugin_var("gemcolob"))) //orange
        )
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, toset, param_6);
    //green
    if (((red == 33) && (green == 93) && (blue == 1)) || ((red == 61) && (green == 134) && (blue == 0))) {
        newcolorg.r = (float)get_plugin_var("gemcolgr") / 255;
        newcolorg.g = (float)get_plugin_var("gemcolgg") / 255;
        newcolorg.b = (float)get_plugin_var("gemcolgb") / 255;
        newcolorg.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcolorg, param_6);
    }
    //red
    if (((red == 228) && (green == 4) && (blue == 8)) || ((red == 228) && (green == 1) && (blue == 1))) {
        newcolorr.r = (float)get_plugin_var("gemcolrr") / 255;
        newcolorr.g = (float)get_plugin_var("gemcolrg") / 255;
        newcolorr.b = (float)get_plugin_var("gemcolrb") / 255;
        newcolorr.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcolorr, param_6);
    }
    //yellow
    if (((red == 201) && (green == 164) && (blue == 8))) {
        newcolory.r = (float)get_plugin_var("gemcolyr") / 255;
        newcolory.g = (float)get_plugin_var("gemcolyg") / 255;
        newcolory.b = (float)get_plugin_var("gemcolyb") / 255;
        newcolory.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcolory, param_6);
    }
    //blue
    if (((red == 2) && (green == 82) && (blue == 139)) || ((red == 1) && (green == 53) && (blue == 107))) {
        newcolorb.r = (float)get_plugin_var("gemcolbr") / 255;
        newcolorb.g = (float)get_plugin_var("gemcolbg") / 255;
        newcolorb.b = (float)get_plugin_var("gemcolbb") / 255;
        newcolorb.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcolorb, param_6);
    }
    //orange
    if (((red == 190) && (green == 47) && (blue == 4)) || ((red == 207) && (green == 38) && (blue == 1))) {
        newcoloro.r = (float)get_plugin_var("gemcolor") / 255;
        newcoloro.g = (float)get_plugin_var("gemcolog") / 255;
        newcoloro.b = (float)get_plugin_var("gemcolob") / 255;
        newcoloro.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcoloro, param_6);
    }
    //OD
    if ((red == 193) && (green == 176) && (blue == 147)) {
        newcolorod.r = (float)get_plugin_var("gemcolodr") / 255;
        newcolorod.g = (float)get_plugin_var("gemcolodg") / 255;
        newcolorod.b = (float)get_plugin_var("gemcolodb") / 255;
        newcolorod.a = 1.0;
        return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, &newcolorod, param_6);
    }
    return HOOK_CONTINUE(DoSetColor, bool(*)(void*, void*, void*, Color*, Color*, bool), component, proppath, propinfo, color, toset, param_6);
}

void InitGemColorHooks()
{
    uint64_t base_address = get_base_address();

    UpdateColors = (void*)(base_address + 0x00f94a70);
    DoSetColor = (void*)(base_address + 0x001a7320);

    HOOK(UpdateColors);
    HOOK(DoSetColor);
}

void DestroyGemColorHooks()
{
    UNHOOK(UpdateColors);
    UNHOOK(DoSetColor);
}