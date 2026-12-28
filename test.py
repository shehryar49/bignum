import sys

limb = 'ffffffff'
X = ''
Y = ''
for i in range(int(sys.argv[1])):
    X += limb

X = int(X, 16)
Y = X
print(hex(X*Y))
