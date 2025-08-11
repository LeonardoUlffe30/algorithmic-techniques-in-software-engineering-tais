#include <deque>
#include <limits>
#include "DigrafoValorado.h"
#include "IndexPQ.h"

template <typename Valor>
class Dijkstra {
public:
	Dijkstra(DigrafoValorado<Valor> const& g, int orig) : origen(orig), // modificar para minimo de longitud
		dist(g.V(), INF), ulti(g.V()), pq(g.V()), numCam(g.V(), 0) {
		dist[origen] = 0;
		numCam[origen] = 1;
		pq.push(origen, 0);
		while (!pq.empty()) {
			int v = pq.top().elem; pq.pop();
			for (auto a : g.ady(v))
				relajar(a);
		}
	}

	bool hayCamino(int v) const { return dist[v] != INF; }

	Valor distancia(int v) const { return dist[v]; }

	int numeroCaminos(int v) const { return numCam[v]; }

private:
	const Valor INF = std::numeric_limits<Valor>::max();
	int origen;
	std::vector<Valor> dist;
	std::vector<int> numCam;
	std::vector<AristaDirigida<Valor>> ulti;
	IndexPQ<Valor> pq;
	void relajar(AristaDirigida<Valor> a) {
		int v = a.desde(), w = a.hasta();
		if (dist[w] > dist[v] + a.valor()) {
			dist[w] = dist[v] + a.valor(); ulti[w] = a;
			numCam[w] = numCam[v];
			pq.update(w, dist[w]);
		}
		else if (dist[w] == dist[v] + a.valor())
			numCam[w] += numCam[v];
	}
};
