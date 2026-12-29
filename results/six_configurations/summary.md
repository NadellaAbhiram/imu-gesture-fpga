# Six configurations on the 50 test drawings

Class columns: precision, recall of the integer model.

| Configuration | Float | Integer | Same answer | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|---|---|---|
| CNN raw | 49/50 | 49/50 | 50/50 | 1.00, 1.00 | 0.91, 1.00 | 1.00, 1.00 | 1.00, 0.90 | 1.00, 1.00 |
| CNN fir | 48/50 | 48/50 | 50/50 | 1.00, 1.00 | 0.91, 1.00 | 0.91, 1.00 | 1.00, 0.80 | 1.00, 1.00 |
| CNN iir | 49/50 | 49/50 | 50/50 | 1.00, 1.00 | 1.00, 0.90 | 0.91, 1.00 | 1.00, 1.00 | 1.00, 1.00 |
| SNN raw | 46/50 | 46/50 | 50/50 | 0.91, 1.00 | 0.83, 1.00 | 1.00, 0.90 | 0.89, 0.80 | 1.00, 0.90 |
| SNN fir | 48/50 | 48/50 | 50/50 | 0.91, 1.00 | 1.00, 1.00 | 0.91, 1.00 | 1.00, 0.90 | 1.00, 0.90 |
| SNN iir | 47/50 | 47/50 | 50/50 | 0.91, 1.00 | 1.00, 0.90 | 0.91, 1.00 | 1.00, 0.90 | 0.90, 0.90 |

## CNN raw

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 10 | 0 | 0 | 0 |
| square | 0 | 0 | 10 | 0 | 0 |
| triangle | 0 | 1 | 0 | 9 | 0 |
| stroke | 0 | 0 | 0 | 0 | 10 |

## CNN fir

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 10 | 0 | 0 | 0 |
| square | 0 | 0 | 10 | 0 | 0 |
| triangle | 0 | 1 | 1 | 8 | 0 |
| stroke | 0 | 0 | 0 | 0 | 10 |

## CNN iir

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 9 | 1 | 0 | 0 |
| square | 0 | 0 | 10 | 0 | 0 |
| triangle | 0 | 0 | 0 | 10 | 0 |
| stroke | 0 | 0 | 0 | 0 | 10 |

## SNN raw

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 10 | 0 | 0 | 0 |
| square | 0 | 0 | 9 | 1 | 0 |
| triangle | 0 | 2 | 0 | 8 | 0 |
| stroke | 1 | 0 | 0 | 0 | 9 |

## SNN fir

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 10 | 0 | 0 | 0 |
| square | 0 | 0 | 10 | 0 | 0 |
| triangle | 0 | 0 | 1 | 9 | 0 |
| stroke | 1 | 0 | 0 | 0 | 9 |

## SNN iir

| drawn / answered | idle | circle | square | triangle | stroke |
|---|---|---|---|---|---|
| idle | 10 | 0 | 0 | 0 | 0 |
| circle | 0 | 9 | 0 | 0 | 1 |
| square | 0 | 0 | 10 | 0 | 0 |
| triangle | 0 | 0 | 1 | 9 | 0 |
| stroke | 1 | 0 | 0 | 0 | 9 |
