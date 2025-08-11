#include <deque>
#include <limits>
#include "DigrafoValorado.h"
#include "IndexPQ.h"

using Camino = std::deque<int>;

template <typename Valor>
class Dijkstra {
public:
	Dijkstra(DigrafoValorado<Valor> const& g, int orig) : origen(orig), // modificar para minimo de longitud
		dist(g.V(), INF), ulti(g.V()), pq(g.V()), aristas(g.V(), 0) {
		dist[origen] = 0;
		aristas[origen] = 0;
		pq.push(origen, 0);
		while (!pq.empty()) {
			int v = pq.top().elem; pq.pop();
			for (auto a : g.ady(v))
				relajar(a);
		}
	}

	bool hayCamino(int v) const { return dist[v] != INF; }
	Valor distancia(int v) const { return dist[v]; }

	using Camino = std::deque<AristaDirigida<Valor>>;
	Camino camino(int v) const {
		Camino cam;
		// recuperamos el camino retrocediendo
		AristaDirigida<Valor> a;
		for (a = ulti[v]; a.desde() != origen; a = ulti[a.desde()])
			cam.push_front(a);
		cam.push_front(a);
		return cam;
	}

	int numAristas(int v) {
		return aristas[v];
	}
private:
	const Valor INF = INT_MAX;
	int origen;
	std::vector<Valor> dist;
	std::vector<AristaDirigida<Valor>> ulti;
	IndexPQ<Valor> pq;
	std::vector<int> aristas;
	void relajar(AristaDirigida<Valor> a) {
		int v = a.desde(), w = a.hasta();
		int distancia_w_por_v = distancia(v) + a.valor();
		if (dist[w] > distancia_w_por_v) {
			dist[w] = distancia_w_por_v; ulti[w] = a;
			aristas[w] = aristas[v] + 1;
			pq.update(w, dist[w]);
		}
		else if (distancia_w_por_v == distancia(w) && aristas[v] + 1 < aristas[w])
			aristas[w] = aristas[v] + 1;
	}

};
