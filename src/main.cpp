#include "delivery_scheduler.hpp"
#include "quad_tree.hpp"
#include "delivery_system.hpp"
#include "network.hpp"
#include <iostream>
#include <sstream>

using namespace std;


void firstScenario(DeliverySystem& system) {  /* New Delivery Request */
    cout<<" \n1- Look up customer and destination details\n";
    system.viewTopOrder();

    auto stops = system.getTopOrderStops();

    cout<<" \n2- Find nearest available vehicle\n";
    system.assignTopOrder();

    cout<<" \n3- Calculate shortest path from vehicle to pickup to destination\n";

    RoadNetwork& r = RoadNetwork::instance();

    auto path = r.shortest_path(stops.first,stops.second);
    cout<<"Shortest path is: ";
    for(auto &stop : path.first){
        cout<<"["<<stop.first<<","<<stop.second<<"]"<<" => ";
    } cout<<"End , with cost = "<<path.second<<endl;
}
void secondScenario(DeliverySystem& system) {  /* Rush Hour Traffic Update */
    cout<<" \n1- Update edge weights for congested roads\n";
    RoadNetwork& r = RoadNetwork::instance();

    cout<<"Road from location [12 87] to location [25 78] had weight = "<<r.getRoadWeight({12,87},{25,78})<<endl;
    system.updateRoads();
    cout<<"Road from location [12 87] to location [25 78] has now weight = "<<r.getRoadWeight({12,87},{25,78})<<endl;

    cout<<" \n2- Precalculated routes are all reset upon updating roads\n";

    cout<<" \n3- Look up customer and destination details\n";
    system.viewTopOrder();
    auto stops = system.getTopOrderStops();

    cout<<" \n4- Find nearest available vehicle\n";
    system.assignTopOrder();

    cout<<" \n5- Calculate shortest path from vehicle to pickup to destination\n";


    auto path = r.shortest_path(stops.first,stops.second);
    cout<<"Shortest path is: ";
    for(auto &stop : path.first){
        cout<<"["<<stop.first<<","<<stop.second<<"]"<<" => ";
    } cout<<"End , with cost = "<<path.second<<endl;
}

void thirdScenario(DeliverySystem &system){ // Routing all day deliveries
    cout<<" \nGet All Deliveries of the day assigned to nearest vehicles greedly\n";

    auto r = system.optimizeRoutes();

    for (auto& [v, stop] : r) {
        auto& route = stop.first;
        double cost = stop.second; // <-- take it directly from the map
        cout << "Vehicle " << v->getPlate() << " route is: ";
        for (int i = 0; i < route.size(); i++) {
            cout<<route[i];
            cout << " => ";
        }
        cout << "End , with cost = " << cost << endl;
    }
}


int main(){
    DeliverySystem system;

    
    system.initSystem();

    while(1){
        cout<<"\nPlease enter which scenario you want to execute:\n"
            <<"1 - New Delivery Request\n"
            <<"2 - Rush Hour Traffic Update\n"
            <<"3 - Routing all day deliveries\n"
            <<"0 - Exit\n"
            <<"Your choice : ";
            

        string ip;
        cin>>ip;

        int c = stoi(ip);
        if(c==0){
            cout<<"Thank you for using delivery system!";
            break;
        }
        else if(c==1){
            firstScenario(system);
        }
        else if(c==2){
            secondScenario(system);
        }
        else if(c==3){
            thirdScenario(system);
        }
        else{
            cout<<"Incorrect input, please try again\n";
        }
    }
}





