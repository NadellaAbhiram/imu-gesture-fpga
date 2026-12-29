# Board test of the retrained weights, 50 new drawings (log 20261222_171147.log; order idle, square, triangle, circle, stroke, 10 each)

```
recordings 50 seq 51 - 100 warnings []
sample rows ok 50
idle lengths [540, 540, 540, 540, 540, 540, 540, 540, 540, 540]
square lengths [540, 540, 540, 540, 540, 540, 540, 540, 540, 540]
triangle lengths [540, 540, 540, 540, 540, 540, 540, 540, 540, 540]
circle lengths [540, 540, 540, 540, 540, 540, 540, 540, 540, 540]
stroke lengths [540, 261, 201, 360, 540, 540, 540, 540, 261, 327]
board {'CNN raw': 49, 'CNN fir': 48, 'CNN iir': 49, 'SNN raw': 46, 'SNN fir': 48, 'SNN iir': 47}
new {'CNN raw': 49, 'CNN fir': 48, 'CNN iir': 49, 'SNN raw': 46, 'SNN fir': 48, 'SNN iir': 47}
old {'CNN raw': 48, 'CNN fir': 47, 'CNN iir': 46, 'SNN raw': 45, 'SNN fir': 45, 'SNN iir': 42}
board vs python(new) same answer 300 / 300
('CNN', 'raw') {'idle': 10, 'square': 10, 'triangle': 9, 'circle': 10, 'stroke': 10}
('CNN', 'fir') {'idle': 10, 'square': 10, 'triangle': 8, 'circle': 10, 'stroke': 10}
('CNN', 'iir') {'idle': 10, 'square': 10, 'triangle': 10, 'circle': 9, 'stroke': 10}
('SNN', 'raw') {'idle': 10, 'square': 9, 'triangle': 8, 'circle': 10, 'stroke': 9}
('SNN', 'fir') {'idle': 10, 'square': 10, 'triangle': 9, 'circle': 10, 'stroke': 9}
('SNN', 'iir') {'idle': 10, 'square': 10, 'triangle': 9, 'circle': 9, 'stroke': 9}
wrong:
(11, 'SNN', 'raw', 'square', 'triangle')
(24, 'SNN', 'raw', 'triangle', 'circle')
(26, 'SNN', 'raw', 'triangle', 'circle')
(27, 'SNN', 'iir', 'triangle', 'square')
(28, 'CNN', 'fir', 'triangle', 'square')
(30, 'CNN', 'raw', 'triangle', 'circle')
(30, 'CNN', 'fir', 'triangle', 'circle')
(30, 'SNN', 'fir', 'triangle', 'square')
(35, 'CNN', 'iir', 'circle', 'square')
(35, 'SNN', 'iir', 'circle', 'stroke')
(46, 'SNN', 'raw', 'stroke', 'idle')
(46, 'SNN', 'fir', 'stroke', 'idle')
(46, 'SNN', 'iir', 'stroke', 'idle')
['idle', 'circle', 'square', 'triangle', 'stroke']
CNN IIR
[[10  0  0  0  0]
 [ 0  9  1  0  0]
 [ 0  0 10  0  0]
 [ 0  0  0 10  0]
 [ 0  0  0  0 10]]
SNN IIR
[[10  0  0  0  0]
 [ 0  9  0  0  1]
 [ 0  0 10  0  0]
 [ 0  0  1  9  0]
 [ 1  0  0  0  9]]
```
