#include <stdio.h>
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <GoldHEN/Common.h>
#include <orbis/libkernel.h>
#include <orbis/Sysmodule.h>
#include "plugin_common.h"

void(*ApplyCameraShake)(long, void*, void*, void*);
HOOK_INIT(ApplyCameraShake);
void ApplyCameraShake_hook(long param_1, void* param_2, void* param_3, void* param_4) {
    bool noshake = (get_plugin_var("noshake") != 0);
    if (noshake)
        return;
    HOOK_CONTINUE(ApplyCameraShake, void (*)(long, void*, void*, void*), param_1, param_2, param_3, param_4);
    return;
}

bool(*IsEmoteCamGroup)(void*);
HOOK_INIT(IsEmoteCamGroup);
bool IsEmoteCamGroup_hook(void* param_1) {
    int force = get_plugin_var("player_intros");
    int once = get_plugin_var("player_intros_once");
    int once_played = get_plugin_var("player_intro_played");

    if (force == 1)
        return true;

    if (once == 1 && once_played < 10) {
        set_plugin_var("player_intro_played", (once_played + 1)); // why do i have to run this 10 times
        return true;
    }
    //HOOK_CONTINUE doesn't work here so I just copied the ghidra pseudocode
    //this sucks - LX
    if (*(char*)(param_1 + 0x8990) == '\0') {
        return false;
    }
    if (*(char*)(param_1 + 0x8991) != '\0') {
        return false;
    }
    return *(char*)(param_1 + 0xb54) != '\0';
}

void(*ApplyLensFlare1);
void(*ApplyLensFlare2);
void(*ApplyLensFlare3);
void(*ApplyLensFlare4);
char LensFlarePatch1[] = { 0xc7, 0x45, 0xac, 0x00, 0x00, 0x80, 0x3f, 0x90 };
char LensFlarePatch2[] = { 0x31, 0xd2, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
char LensFlarePatch3[] = { 0xc5, 0xea, 0x59, 0xd2, 0x90, 0x90, 0x90, 0x90 };
char LensFlarePatch4[] = { 0xe9, 0xbf, 0x00, 0x00, 0x00, 0x90 };
// this is jank but im just rewriting axos goldhen patch in a plugin
void toggle_lens_flare(bool toggle) {
    if (toggle) {
        char LensFlarePatch1[] = { 0xc7, 0x45, 0xac, 0x00, 0x00, 0x80, 0x3f, 0x90 };
        sceKernelMprotect(ApplyLensFlare1, sizeof(LensFlarePatch1), VM_PROT_ALL);
        memcpy(ApplyLensFlare1, LensFlarePatch1, sizeof(LensFlarePatch1));

        char LensFlarePatch2[] = { 0x31, 0xd2, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90 };
        sceKernelMprotect(ApplyLensFlare2, sizeof(LensFlarePatch2), VM_PROT_ALL);
        memcpy(ApplyLensFlare2, LensFlarePatch2, sizeof(LensFlarePatch2));

        char LensFlarePatch3[] = { 0xc5, 0xea, 0x59, 0xd2, 0x90, 0x90, 0x90, 0x90 };
        sceKernelMprotect(ApplyLensFlare3, sizeof(LensFlarePatch3), VM_PROT_ALL);
        memcpy(ApplyLensFlare3, LensFlarePatch3, sizeof(LensFlarePatch3));

        char LensFlarePatch4[] = { 0xe9, 0xbf, 0x00, 0x00, 0x00, 0x90 };
        sceKernelMprotect(ApplyLensFlare4, sizeof(LensFlarePatch4), VM_PROT_ALL);
        memcpy(ApplyLensFlare4, LensFlarePatch4, sizeof(LensFlarePatch4));
        return;
    } else {
        char LensFlarePatch1[] = { 0x48, 0xc7, 0x45, 0xa8, 0x00, 0x00, 0x00, 0x00 };
        sceKernelMprotect(ApplyLensFlare1, sizeof(LensFlarePatch1), VM_PROT_ALL);
        memcpy(ApplyLensFlare1, LensFlarePatch1, sizeof(LensFlarePatch1));

        char LensFlarePatch2[] = { 0x41, 0x8b, 0x94, 0x24, 0xf4, 0x00, 0x00, 0x00 };
        sceKernelMprotect(ApplyLensFlare2, sizeof(LensFlarePatch2), VM_PROT_ALL);
        memcpy(ApplyLensFlare2, LensFlarePatch2, sizeof(LensFlarePatch2));

        char LensFlarePatch3[] = { 0xc5, 0xe2, 0x59, 0x1d, 0xd9, 0x9a, 0xe0, 0x00 };
        sceKernelMprotect(ApplyLensFlare3, sizeof(LensFlarePatch3), VM_PROT_ALL);
        memcpy(ApplyLensFlare3, LensFlarePatch3, sizeof(LensFlarePatch3));

        char LensFlarePatch4[] = { 0x0f, 0x84, 0xbe, 0x00, 0x00, 0x00 };
        sceKernelMprotect(ApplyLensFlare4, sizeof(LensFlarePatch4), VM_PROT_ALL);
        memcpy(ApplyLensFlare4, LensFlarePatch4, sizeof(LensFlarePatch4));
        return;
    }
}

void(*ApplyLensFlare1);
void(*ApplyLensFlare2);
void(*ApplyLensFlare3);
void(*ApplyLensFlare4);

void InitCameraHooks()
{
    uint64_t base_address = get_base_address();

    ApplyCameraShake = (void*)(base_address + 0x0104c480);
    ApplyLensFlare1 = (void*)(base_address + 0x0047d27e);
    ApplyLensFlare2 = (void*)(base_address + 0x0047cdb9);
    ApplyLensFlare3 = (void*)(base_address + 0x0047d033);
    ApplyLensFlare4 = (void*)(base_address + 0x0047d069);
    IsEmoteCamGroup = (void*)(base_address + 0x00d2a250);
    
    HOOK(ApplyCameraShake);
    HOOK(IsEmoteCamGroup);
}

void DestroyCameraHooks()
{
    UNHOOK(ApplyCameraShake);
    UNHOOK(IsEmoteCamGroup);
}