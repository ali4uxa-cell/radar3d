// Radar3D: наклоняет миникарту. Только пробная версия для GTA SA 2.00, 32 бита
#include <mod/amlmod.h>
#include <math.h>
#include <stdint.h>

MYMOD(my.gtasa.radar3d, Radar3D, 0.1, Me)
NEEDGAME(com.rockstargames.gtasa)

#define TILT   0.20f    // перспектива: больше - сильнее сужается верх (0 - нет)
#define SQUASH 0.75f    // сжатие по высоте: меньше - сильнее наклон (1 - нет)

struct Vec2 { float x, y; };
static void (*Point_orig)(Vec2*, const Vec2*);
static int* RsGlobal;

static void Point_hook(Vec2* out, const Vec2* in)
{
    Vec2 p = *in;                          // out и in могут быть одним и тем же
    Point_orig(out, &p);

    Vec2 zero = {0.0f, 0.0f}, one = {1.0f, 0.0f}, c, e;
    Point_orig(&c, &zero);
    Point_orig(&e, &one);
    float dx = e.x - c.x, dy = e.y - c.y;
    float R = sqrtf(dx*dx + dy*dy);
    // большая карта в меню намного крупнее радара: её не трогаем
    if (R < 1.0f || R > (float)RsGlobal[2] * 0.25f) return;

    float u = (out->x - c.x) / R, v = (out->y - c.y) / R;
    float d = 1.0f - TILT * v;
    if (d < 0.4f) d = 0.4f;
    out->x = c.x + u / d * R;
    out->y = c.y + v * SQUASH / d * R;
}

ON_MOD_LOAD()
{
    void* game = aml->GetLibHandle("libGTASA.so");
    if (!game) return;
    RsGlobal = (int*)aml->GetSym(game, "RsGlobal");
    void* point = (void*)aml->GetSym(game, "_ZN6CRadar32TransformRadarPointToScreenSpaceER9CVector2DRKS0_");
    if (!RsGlobal || !point) return;
    aml->Hook(point, (void*)Point_hook, (void**)&Point_orig);
}
