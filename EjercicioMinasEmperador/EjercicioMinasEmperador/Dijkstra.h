#include <deque>
#include <limits>
#include "GrafoValorado.h"
#include "IndexPQ.h"
#include <limits.h>

template <typename Valor>
class Dijkstra {
public:
	Dijkstra(GrafoValorado<Valor> const& g, int origen) : // modificar para minimo de longitud
		origen(origen), resiste(g.V(), INF), pq(g.V()) {
		resiste[origen] = 0;
		pq.push(origen, 0);
		
		while (!pq.empty()) {
			int v = pq.top().elem; pq.pop();
			for (auto a : g.ady(v))
				relajar(a, v);
		}
	}

	bool hayCamino(int v) const { return resiste[v] != INF; }
	Valor resistencia(int v) const { return resiste[v]; }

private:
	const Valor INF = std::numeric_limits<Valor>::max();
	int origen;
	std::vector<Valor> resiste;
	IndexPQ<Valor> pq;
	
	void relajar(Arista<Valor> a, int v) {
		int w = a.otro(v);
		int maximo = std::max(resiste[v], a.valor());
		if (resiste[w] > maximo) { // resiste[w] debe contener el minimo del valor maximo de la arista de todos los recorridos
			resiste[w] = maximo;
			pq.update(w, resiste[w]);
		}
	}
};
