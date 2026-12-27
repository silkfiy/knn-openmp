import numpy as np, time
from sklearn.neighbors import KNeighborsClassifier

tr = np.loadtxt("train_small.csv", delimiter=","); te = np.loadtxt("test_small.csv", delimiter=",")
print(tr.shape)
print(te.shape)
clf = KNeighborsClassifier(n_neighbors=5, algorithm="brute", n_jobs=1).fit(tr[:, :-1], tr[:, -1].astype(int))
t0 = time.perf_counter(); pred = clf.predict(te[:, :-1]); print(time.perf_counter() - t0)
print((pred == te[:, -1]).mean())

cpp_pred = np.loadtxt("pred.csv", dtype=int, ndmin=1)
sk = np.asarray(pred).astype(int)   # in case labels are strings

assert cpp_pred.shape == sk.shape, (cpp_pred.shape, sk.shape)
diff = np.flatnonzero(cpp_pred != sk)
print(len(diff), "mismatches")
for i in diff[:10]:
    print(i, cpp_pred[i], sk[i])
