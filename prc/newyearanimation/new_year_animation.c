#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <signal.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#endif

#define MAXW      110
#define MAXH      50
#define MAXFW     4            /* max fireworks at once */
#define NCONF     55           /* confetti pieces       */
#define NSTAR     40           /* background stars      */
#define COUNT     100          /* countdown frames (10 s @ 100 ms) */
#define TRANS     8            /* transition frames     */
#define PARTY     320          /* celebration frames    */
#define TOTAL     (COUNT + TRANS + PARTY)

#define ART_ROWS  44
#define ART_COLS  102
#define PX        1            /* left info panel: x position */
#define PW        26           /* left info panel: width      */

/* ---------- screen buffer (size chosen at start-up) ---------- */
static int  W = 78, H = 24, scale = 2, fx = 0, fy = 1;
static int  overlay = 0;       /* 1 = only draw over light/empty cells */
static char scr[MAXH][MAXW];
static int  col[MAXH][MAXW];

static const int rb[6] = {91, 93, 92, 96, 94, 95};   /* rainbow colors */

/* ---------- MY ASCII FACE ---------- */
static const char *ART[ART_ROWS] = {
    "                                                ...:::^^^:..",
    "                                             ..:^^^^^^^^^^^^^:....",
    "                                           .^^^^^^^:^^^^::::::::^^~^^.",
    "                                         :^^^^::::::::....:::^:.::^^~~^:",
    "                                       :^^^::::^^^::....::^^~~^:..::^^^~^.",
    "                                     .^^::::::::::::^^~!7???J?7~^:..:^~^~~:",
    "                                    :^::.::..:::^~!7JJYYY55555YJ?!^:.::^^^~:",
    "                                   :::.......:^!7JY5555PPPPPPPPP5YJ7~:.:^^^~:",
    "                                  ::........^!?JY555PPPPGGGGGGPPPP5Y?!^:^^^^^.",
    "                                 ::........^7JYY555PPPPGGGGGGGGPPPP5YJ7^:^:^^^.",
    "                                .:.......:!JYYY55PPPGGGGGGGGGGPPPPPP5YJ!::::^^^",
    "                                ::......^?YYYYY5YY55PGGGGGGGGGGGPPPPP5Y?^.:.:^^.",
    "                               :::::...~JYYY555PP5YJJJY5PGGGGGGGGGGGPP5J~....:^:",
    "                               ^:.~!^:^JY555YJ??7?JYYYYY5PPGPPPP55YYYYYJ!....::^.",
    "                              .:..?Y?!7Y5PPP5YJJ!^~YJJYY5PPPP5YYYYYYYYYY7.....:^:",
    "                              ^:.:YYY?J5PPPPPPP55YYYYY5Y5PGP5YYJ777YY5557......::",
    "                             .~...75YJY5PPPGGGPPPPP5PP555PGPY55Y!~75?7JY^  ....:^.",
    "                             :^.. .YPYJ55PPPGGGGGGGGGPP5PPPP5555YY555Y5Y:   ....^^",
    "                             :^....^7?J55PPPPGGGGGGGP555PPPP5PPPPPPPPPP5:    ...:~.",
    "                             ::....  :JY55PPPPGGGPPPY555PGGP5PPGGGGGGPPJ........:~^",
    "                             ^:....  .?Y555PPPPGGGGP55YY5P555PGGGGGPPP5^ .:.....:~^",
    "                            .^..::..  ~Y5555PPPPPPGGPPPP5555PPGGPPPPP5~  ..::::.:~:",
    "                            ::.:::.....!Y5555P55JJY555PPPPPPPPPPPPPPY^    .::::.:~^",
    "                           :^..:::......~YYYY5555J?JYYJJJJYYYY55PP5?:    ...:::::~~:",
    "                           ^^.::::...... ~JYY55555YJYYYYYYYJ55555J^      ....::::^!~.",
    "                          :^^:::::.:.....:!?JY555PPP55YYY55555Y7^     ......::::::^!^",
    "                          ::^::..:.:.....:!7??Y555PPPPPPPP55J!:      .......:::::::~!:",
    "                          .^::...........:!?J??JY555PPPP55Y?^       .....:.:::::::::~~.",
    "                          :~:.............~JYYJJJJJYYYYJJJ?7^.::.  ......::::::::::^:^^",
    "                       .:^::..............~?YY5YYYYYJJJJJ?7^ ^!:........:::::::::^~^:^:",
    "                .:^^~!!7~:::.::..... .....~?JY55555555YYYY?7^.^J7:.......::::::::::~~^^:",
    "              :!?J55GGPY~^:......... . ..:7JJY55PPP555555YJ7~.^55!:.......::::::^::^^^^^.",
    "        .:~7YPGBBBBBBGPY^:..........   ..^JYYY5PPPPPPPP55YJJ!:^PPY!:.......::::::^^^:^~5GP5?:",
    "      :YGB####BBBBBBGP57......  .. .. ...!JYY55PPPPPPPP55YYJ7^7GGPY~:.......:::::::^^^JGB###B~",
    "     .G#BBBBB#BBBBBBGGY7^::.  ...    ..:^!JY555PPPPPPPPP555YJ7YBBPPJ!.........::::::::!5B##B#B:",
    "     J##B########BBBBGGPPGP?~::::.   :7J?7J5PPPPPPPPPPPPPP55YJGBBBG5?^..........:::::::~PB#B##P.",
    "    ^GB##########B####BB##BBGPYJ!~^!!YGB5555PPPPPPPPPPPPPPP5YYBBBBBBP7^........:::::::::!B#B###Y",
    "    5BB#######B##B####BBBGBBBBBBGGGGGBBBGPPPPPPPPPPPPPPPPPP5Y5BBBBBBBPJ~....:::::::....::5BB####~",
    "   !BBB#######BB#B######BBBBGGB####BBBB#G5PPPPPPPPPPPPPPPPP5YPB#BBBBBBGY7~:.::::::....:.:YB##B##G.",
    "  .PB#BB######BB#########BBBB######BBB##B55PPPPPPPPPPPPPPP55YGB#BBBBBBBGP57:.::::::.....^PB#B####J",
    "  ?BB#BBB#B###BB########BB#########BBBBBBGP5PPPPPPPPPPPPPP55PB##BBBBBBBBBG5J^.::::::::.:JBB#######~",
    "  BBB##BBB#B#BBB######BBBBB########BBBBBBB#BPPPPPPPPPPPPPPPGBB##BB####BBBBGG7....:::::.7BB#####BB#P.",
    "  BBBB##BBBBBBGB######BB#BGB#########BB##BB&#BPPPPPPGPPPPPB#BB##########BB#BP!^^^::^::?GBBBB###BBB#7",
    "  BBBBB###BBBBGB######BB##BB##########BB##B#&&#GPPGGGGGGP#&#B###########B###BGPP577YJ5B#BBB###BBBB#G."
};
static char base[ART_ROWS][ART_COLS + 1];   /* original portrait   */
static char g[ART_ROWS][ART_COLS + 1];      /* this frame's copy   */
static unsigned char eyeflag[ART_ROWS][ART_COLS];

/* eye boxes inside the portrait (row, column ranges) */
#define LE_R0 13
#define LE_R1 14
#define LE_C0 44
#define LE_C1 53
#define RE_R0 15
#define RE_R1 16
#define RE_C0 61
#define RE_C1 72

/* ---------- 3x5 digit font ---------- */
static const char *font[10][5] = {
    {"111","101","101","101","111"},
    {"010","110","010","010","111"},
    {"111","001","111","100","111"},
    {"111","001","111","001","111"},
    {"101","101","111","001","001"},
    {"111","100","111","001","111"},
    {"111","100","111","101","111"},
    {"111","001","001","001","001"},
    {"111","101","111","101","111"},
    {"111","101","111","001","111"}
};

/* ---------- firework particle directions (16 rays) ---------- */
static const int DX[16] = { 8, 7, 6, 3, 0,-3,-6,-7,-8,-7,-6,-3, 0, 3, 6, 7};
static const int DY[16] = { 0, 2, 3, 4, 4, 4, 3, 2, 0,-2,-3,-4,-4,-4,-3,-2};

typedef struct { int on, x, y, ty, age, state, c, kind; } Firework;

static Firework fw[MAXFW];
static int sx[NSTAR], sy[NSTAR];
static int cx[NCONF], cy[NCONF], cs[NCONF], cc[NCONF];
static char cch[NCONF];

/* ---------- helpers ---------- */
static void sleep_ms(int ms)
{
    if (ms <= 0) return;
#ifdef _WIN32
    Sleep(ms);
#else
    struct timespec t;
    t.tv_sec  = ms / 1000;
    t.tv_nsec = (long)(ms % 1000) * 1000000L;
    nanosleep(&t, NULL);
#endif
}

static void on_int(int sig)
{
    (void)sig;
    printf("\033[0m\033[?25h\n");
    exit(0);
}

static void init_console(void)
{
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode)) SetConsoleMode(h, mode | 0x0004); /* ANSI */
#endif
}

static void detect_size(int *cols, int *rows)
{
    *cols = 0; *rows = 0;
#ifdef _WIN32
    {
        CONSOLE_SCREEN_BUFFER_INFO ci;
        if (GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci)) {
            *cols = ci.srWindow.Right  - ci.srWindow.Left + 1;
            *rows = ci.srWindow.Bottom - ci.srWindow.Top  + 1;
        }
    }
#elif defined(TIOCGWINSZ)
    {
        struct winsize ws;
        if (ioctl(1, TIOCGWINSZ, &ws) == 0) { *cols = ws.ws_col; *rows = ws.ws_row; }
    }
#endif
}

static void clear_buf(void)
{
    int x, y;
    for (y = 0; y < H; y++)
        for (x = 0; x < W; x++) { scr[y][x] = ' '; col[y][x] = 0; }
}

static void plot(int x, int y, char ch, int c)
{
    if (x < 0 || x >= W || y < 0 || y >= H) return;
    if (overlay && !strchr(" .:^~", scr[y][x])) return;   /* keep the face visible */
    scr[y][x] = ch;
    col[y][x] = c;
}

/* transparent text: spaces are skipped */
static void put(int x, int y, const char *s, int c)
{
    int i;
    for (i = 0; s[i]; i++) if (s[i] != ' ') plot(x + i, y, s[i], c);
}

/* solid text: spaces overwrite what is behind */
static void put_solid(int x, int y, const char *s, int c)
{
    int i;
    for (i = 0; s[i]; i++) plot(x + i, y, s[i], c);
}

static void put_rainbow(int x, int y, const char *s, int frame)
{
    int i;
    for (i = 0; s[i]; i++)
        if (s[i] != ' ') plot(x + i, y, s[i], rb[(i + frame / 2) % 6]);
}

static int center_x(const char *s) { return (W - (int)strlen(s)) / 2; }

static void render(void)
{
    static char out[MAXH * MAXW * 10 + 64];
    int x, y, p = 0, cur = -1;

    p += sprintf(out + p, "\033[H");
    for (y = 0; y < H; y++) {
        for (x = 0; x < W; x++) {
            if (col[y][x] != cur) {
                cur = col[y][x];
                if (cur == 0) p += sprintf(out + p, "\033[0m");
                else          p += sprintf(out + p, "\033[1;%dm", cur);
            }
            out[p++] = scr[y][x];
        }
        if (y < H - 1) out[p++] = '\n';
    }
    p += sprintf(out + p, "\033[0m");
    fwrite(out, 1, (size_t)p, stdout);
    fflush(stdout);
}

/* ---------- the portrait ---------- */
static void init_art(void)
{
    int r, c;
    for (r = 0; r < ART_ROWS; r++) {
        size_t n = strlen(ART[r]);
        memset(base[r], ' ', ART_COLS);
        if (n > ART_COLS) n = ART_COLS;
        memcpy(base[r], ART[r], n);
        base[r][ART_COLS] = '\0';
    }
    memset(eyeflag, 0, sizeof eyeflag);
    for (r = LE_R0; r <= LE_R1; r++) for (c = LE_C0; c <= LE_C1; c++) eyeflag[r][c] = 1;
    for (r = RE_R0; r <= RE_R1; r++) for (c = RE_C0; c <= RE_C1; c++) eyeflag[r][c] = 1;
}

/* color of every character: shimmering aura, golden face, blue clothes */
static int tone(char ch, int row, int frame, int iseye)
{
    if (iseye && strchr("!7?^~", ch)) return 96;            /* glowing eyes */
    if (ch == ' ' || strchr(".:^~", ch)) return rb[((row + frame / 3) / 3) % 6];
    if (strchr("!7?J", ch)) return 97;
    if (strchr("Y5", ch))   return 93;
    if (strchr("PG", ch))   return 91;
    return 94;
}

static void draw_art(int frame, int leftClosed, int rightClosed)
{
    int x, y, c, r, first, last;

    memcpy(g, base, sizeof g);
    if (leftClosed)                               /* closed eyelid */
        for (c = LE_C0; c <= LE_C1; c++) { g[LE_R0][c] = 'Y'; g[LE_R1][c] = 'P'; }
    if (rightClosed)
        for (c = RE_C0; c <= RE_C1; c++) { g[RE_R0][c] = 'Y'; g[RE_R1][c] = 'P'; }

    for (y = 0; y < ART_ROWS / scale; y++) {
        r = y * scale;
        first = -1; last = -1;
        for (x = 0; x < ART_COLS / scale; x++)
            if (g[r][x * scale] != ' ') { if (first < 0) first = x; last = x; }
        if (first < 0) continue;
        for (x = first; x <= last; x++) {
            c = x * scale;
            plot(fx + x, fy + y, g[r][c], tone(g[r][c], y, frame, eyeflag[r][c]));
        }
    }
}

/* party hat on top of the head */
static void draw_hat(int frame)
{
    int hc = rb[(frame / 4) % 6], hc2 = rb[(frame / 4 + 3) % 6];
    if (scale == 1) {
        put_solid(fx + 55, fy + 0, "*",            (frame / 2) % 2 ? 93 : 97);
        put_solid(fx + 54, fy + 1, "/\\",          hc);
        put_solid(fx + 53, fy + 2, "/**\\",        hc2);
        put_solid(fx + 52, fy + 3, "/::::\\",      hc);
        put_solid(fx + 51, fy + 4, "/******\\",    hc2);
        put_solid(fx + 50, fy + 5, "/::::::::\\",  hc);
        put_solid(fx + 49, fy + 6, "/__________\\", hc2);
    } else {
        put_solid(fx + 27, fy + 0, "*",            (frame / 2) % 2 ? 93 : 97);
        put_solid(fx + 26, fy + 1, "/\\",          hc);
        put_solid(fx + 25, fy + 2, "/**\\",        hc2);
        put_solid(fx + 24, fy + 3, "/____\\",      hc);
    }
}

static void draw_bubble(const char *msg)
{
    char line[40];
    sprintf(line, "| %-15s |", msg);
    put_solid(PX,      15, "+-----------------+", 97);
    put_solid(PX,      16, line,                  97);
    put_solid(PX,      17, "+-----------------+", 97);
    plot(PX + 19, 16, '>', 97);
}

/* ---------- scene pieces ---------- */
static void init_scene(void)
{
    int i;
    for (i = 0; i < NSTAR; i++) { sx[i] = rand() % W; sy[i] = rand() % (H / 2); }
    for (i = 0; i < NCONF; i++) {
        cx[i]  = rand() % W;
        cy[i]  = rand() % H;
        cs[i]  = 1 + rand() % 3;
        cc[i]  = rb[rand() % 6];
        cch[i] = "*+o~^"[rand() % 5];
    }
    for (i = 0; i < MAXFW; i++) fw[i].on = 0;
}

static void draw_stars(int frame)
{
    int i;
    for (i = 0; i < NSTAR; i++)
        plot(sx[i], sy[i], ".+*+"[(frame / 3 + i) % 4], (i % 2) ? 97 : 93);
}

static void update_confetti(int frame)
{
    int i;
    for (i = 0; i < NCONF; i++) {
        if (frame % cs[i] == 0) {
            cy[i]++;
            cx[i] += rand() % 3 - 1;
            if (cx[i] < 0) cx[i] = W - 1;
            if (cx[i] >= W) cx[i] = 0;
        }
        if (cy[i] >= H - 1) { cy[i] = 0; cx[i] = rand() % W; }
        plot(cx[i], cy[i], cch[i], cc[i]);
    }
}

static void update_fireworks(int rate)
{
    int i, k, r;
    static const char *set[3] = {"*+.", "@o.", "#x,"};

    for (i = 0; i < MAXFW; i++) {
        Firework *f = &fw[i];

        if (!f->on) {
            if (rand() % 100 < rate) {
                f->on = 1;  f->state = 0;
                f->x  = 4 + rand() % (W - 8);
                f->y  = H - 1;
                f->ty = 2 + rand() % (H / 3);
                f->c  = rb[rand() % 6];
                f->kind = rand() % 3;
                f->age = 0;
            }
            continue;
        }

        if (f->state == 0) {                       /* rocket rising */
            f->y--;
            plot(f->x, f->y, '|', 97);
            plot(f->x, f->y + 1, ':', f->c);
            plot(f->x, f->y + 2, '.', f->c);
            if (f->y <= f->ty) { f->state = 1; f->age = 0; }
        } else {                                   /* explosion */
            f->age++;
            for (r = 0; r < (f->kind == 1 ? 2 : 1); r++) {
                int a = (r == 0) ? f->age : f->age * 2 / 3;
                char ch = set[f->kind][a < 4 ? 0 : (a < 8 ? 1 : 2)];
                if (r == 1) ch = 'o';
                for (k = 0; k < 16; k++) {
                    int px = f->x + DX[k] * a / 5;
                    int py = f->y + DY[k] * a / 6 + a * a / 20;
                    plot(px, py, ch, (r == 0) ? f->c : 97);
                }
            }
            if (f->age > 10) f->on = 0;
        }
    }
}

static void draw_big_digit(int d, int x, int y, int c)
{
    int r, k, a, b;
    for (r = 0; r < 5; r++)
        for (k = 0; k < 3; k++)
            if (font[d][r][k] == '1')
                for (a = 0; a < 2; a++)
                    for (b = 0; b < 4; b++)
                        plot(x + k * 4 + b, y + r * 2 + a, '#', c);
}

static void draw_banner(int frame)
{
    int x0 = PX, y0 = 2, bw = PW, bh = 7, x, y, i;
    const char *t[5] = {"H A P P Y", "N E W", "Y E A R", "2 0 2 7", "~ Cheers! ~"};

    for (y = y0; y < y0 + bh; y++)
        for (x = x0; x < x0 + bw; x++) plot(x, y, ' ', 0);

    for (x = x0; x < x0 + bw; x++) {
        plot(x, y0,          '*', rb[(x + frame) % 6]);
        plot(x, y0 + bh - 1, '*', rb[(x - frame + 600) % 6]);
    }
    for (y = y0 + 1; y < y0 + bh - 1; y++) {
        plot(x0,          y, '*', rb[(y + frame) % 6]);
        plot(x0 + bw - 1, y, '*', rb[(y - frame + 600) % 6]);
    }
    for (i = 0; i < 5; i++) {
        int tx = x0 + (bw - (int)strlen(t[i])) / 2;
        if (i < 3)       put_rainbow(tx, y0 + 1 + i, t[i], frame + i * 4);
        else if (i == 3) put(tx, y0 + 1 + i, t[i], (frame / 3) % 2 ? 93 : 97);
        else             put(tx, y0 + 1 + i, t[i], 96);
    }
}

static void draw_marquee(int frame)
{
    static const char *m = "*** HAPPY NEW YEAR 2027 *** CHEERS *** ";
    int len = (int)strlen(m), x;
    for (x = 0; x < W; x++)
        plot(x, 0, m[(x + frame) % len], rb[(x + frame / 2) % 6]);
}

/* ============================================================ */
int main(int argc, char **argv)
{
    int frame, t, i, cols, rows, large, delay = 100;
    static const char spin[4] = {'|', '/', '-', '\\'};

    init_console();
    detect_size(&cols, &rows);
    large = (cols >= 105 && rows >= 46);
    for (i = 1; i < argc; i++) {
        if      (!strcmp(argv[i], "large")) large = 1;
        else if (!strcmp(argv[i], "small")) large = 0;
        else if (!strcmp(argv[i], "fast"))  delay = 0;
    }
    if (large) { W = 104; H = 46; scale = 1; }
    else       { W = 78;  H = 24; scale = 2; }
    fx = W - ART_COLS / scale;
    fy = 1;

    if (delay > 0) {
        printf("\n  HAPPY NEW YEAR 2027 - ASCII animation\n");
        printf("  Mode   : %s portrait (needs a window of at least %s)\n",
               large ? "FULL-SIZE" : "COMPACT", large ? "105 x 46" : "80 x 24");
        if (cols > 0) printf("  Window : %d x %d\n", cols, rows);
        printf("  Tip    : zoom out (Ctrl + minus) for the full-size face, then run\n");
        printf("           ./newyear large     (compact version: ./newyear small)\n\n");
        printf("  Press ENTER to start... ");
        fflush(stdout);
        getchar();
    }

    srand((unsigned)time(NULL));
    signal(SIGINT, on_int);
    init_art();
    init_scene();
    printf("\033[2J\033[?25l");

    for (frame = 0; frame < TOTAL; frame++) {
        int phase = frame % 40, cycle = frame / 40;
        int lc = 0, rc = 0;
        const char *msg;

        /* ---- blink schedule for the face ---- */
        if (phase >= 30 && phase <= 32) { lc = 1; rc = 1; }      /* blink        */
        if (phase == 35)                { lc = 1; rc = 1; }      /* double blink */
        if (cycle % 3 == 2 && phase >= 12 && phase <= 16) rc = 1; /* wink         */

        clear_buf();
        overlay = 0;
        draw_art(frame, lc, rc);              /* the portrait first            */

        overlay = 1;                          /* effects only on the "aura"    */
        draw_stars(frame);

        if (frame < COUNT) {
            /* ---------------- PHASE 1 : COUNTDOWN ---------------- */
            int n = 10 - frame / 10;
            int c = rb[(frame / 2) % 6];
            msg = n > 5 ? "Get ready..." : (n > 3 ? "Almost there!" : "3 .. 2 .. 1 ..");

            update_fireworks(frame < 50 ? 0 : 6);

            overlay = 0;
            if (n >= 10) {
                draw_big_digit(1, PX,      2, c);
                draw_big_digit(0, PX + 14, 2, c);
            } else {
                draw_big_digit(n, PX + 7, 2, c);
            }
            put_rainbow(PX + 4, 12, "C O U N T D O W N", frame);
            put_rainbow(PX + 6, 13, "T O  2 0 2 7", frame + 6);
            plot(PX, 1, spin[frame % 4], 97);

        } else if (frame < COUNT + TRANS) {
            /* ---------------- PHASE 2 : WIPE / FLASH ------------- */
            int x, y;
            t = frame - COUNT;
            msg = "WOOHOO!!!";
            update_fireworks(40);

            overlay = 0;
            for (y = 0; y < H; y++)
                for (x = 0; x < PW + PX + 2; x++) {
                    int dx = x > (PX + PW / 2) ? x - (PX + PW / 2) : (PX + PW / 2) - x;
                    if (dx <= t * 4 && rand() % 3 == 0)
                        plot(x, y, "*+#"[rand() % 3], rb[rand() % 6]);
                }
            if (t >= 4) put_solid(PX + 6, 6, " !!! 2027 !!! ", 93);

        } else {
            /* ---------------- PHASE 3 : CELEBRATION -------------- */
            t = frame - COUNT - TRANS;
            msg = "Happy New Year!";
            update_fireworks(14);
            update_confetti(frame);

            overlay = 0;
            draw_banner(t);
        }

        overlay = 0;
        draw_bubble(msg);
        draw_hat(frame);
        draw_marquee(frame);
        {
            const char *foot = "Happy New Year 2027!  |  Press Ctrl+C to exit";
            put(center_x(foot), H - 1, foot, 37);
        }

        render();
        sleep_ms(delay);
    }

    /* ---------------- FINALE ---------------- */
    printf("\033[0m\033[2J\033[H\033[?25h");
    printf("\n\n");
    printf("      *     .  *       .     *    .      *\n");
    printf("   .    *      HAPPY NEW YEAR 2027!    .     *\n");
    printf("      *    .      *     .    *       .\n\n");
    printf("      Thank you for watching my animation. :)\n");
    printf("      May the new year bring you joy, health and success!\n\n");
    return 0;
}
