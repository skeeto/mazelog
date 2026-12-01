#include <stdio.h>

#define W 6
#define H 6
enum {R, P, S};
static const char grid[] = {
    S, P, P, S, S, S,
    S, P, P, S, R, P,
    S, P, P, S, S, S,
    R, S, S, P, R, S,
    S, R, S, R, S, R,
    S, P, P, S, S, S,
};
static const signed char moves[] = {
    -1,+0, +1,+0, +0,-1, +0,+1
};

static int solve(int *p, int n, int bestn)
{
    if (p[n] == W*H - 1) {
        for (int i = 0; i <= n; i++) {
            printf("%d%c", p[i]+1, " \n"[i == n]);
        }
        bestn = n;
    } else if (n < bestn-1) {
        int x = p[n] % W;
        int y = p[n] / W;
        int a = grid[p[n]];
        int ux = 0;
        int uy = 0;
        if (n >= 1) {
            int px = p[n-1] % W;
            int py = p[n-1] / W;
            ux = (x>px) - (x<px);
            uy = (y>py) - (y<py);
        }
        for (int i = 0; i < 4; i++) {
            int dx = moves[i*2 + 0];
            int dy = moves[i*2 + 1];
            if (dx == -ux && dy == -uy) continue;
            for (int v = 1; ; v++) {
                int xx = x + v*dx;
                int yy = y + v*dy;
                if (xx<0 || xx>=W || yy<0 || yy>=H) break;
                int t = yy*W + xx;
                if ((grid[t]+1)%3 == a) {
                    p[n+1] = t;
                    bestn = solve(p, n+1, bestn);
                }
            }
        }
    }
    return bestn;
}

int main()
{
    int path[22] = {0};
    solve(path, 0, sizeof(path)/sizeof(*path));
    return 0;
}
