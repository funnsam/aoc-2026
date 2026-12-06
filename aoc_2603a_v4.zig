const std = @import("std");

const Pos = struct {
    x: u8,
    y: u8,
};

const MAX_TREES = 256 * 256;
var trees: [MAX_TREES]Pos = undefined;
var trees_cnt: usize = 0;

var trees_h: [256]u256 = @splat(0);
var trees_v: [256]u256 = @splat(0);
var trees_d: [512]u256 = @splat(0);

pub fn main(init: std.process.Init) !void {
    var buf: [256]u8 = undefined;
    var stdin = std.Io.File.stdin().reader(init.io, &buf);

    var y: u8 = 0;
    while (try stdin.interface.takeDelimiter('\n')) |line| : (y += 1) {
        for (0.., line) |x, c| {
            if (c != '#') continue;

            trees[trees_cnt] = .{ .x = @intCast(x), .y = y };
            trees_cnt += 1;

            trees_h[y] |= @as(u256, 1) << @intCast(x);
            trees_v[x] |= @as(u256, 1) << y;
            trees_d[@as(u9, 256) + y - x] |= @as(u256, 1) << @intCast(x);
        }
    }

    var ans: usize = 0;
    for (trees[0..trees_cnt]) |tree| {
        const h = (trees_h[tree.y] >> tree.x) >> 1;
        const v = (trees_v[tree.x] >> tree.y) >> 1;
        const d = (trees_d[@as(u9, 256) + tree.y - tree.x] >> tree.x) >> 1;

        ans += @popCount(h & v & d);
    }

    std.log.info("{}", .{ans});
}
