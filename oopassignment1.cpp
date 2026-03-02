//Name: Syeda Eisha Tahir, Roll Number:25K-0527, Section:BCS-2G
//uml in doc file
//variable eg static etc and function reasonings in comments and copied data reasonings in doc
#include<iostream>
#include<string>
using namespace std;

//class 1
class vehicleInfo{
	private:
		static const int maxCc=660;   //all abjects share this in memory
		const int* engLimitPtr; //can only be read not modified
		string color;
		string transmission;
		string fuel;
		int cc;
		string body;
		
	public:
		//default vehicleInfo used to initialise data members to default values as details are unknown
		vehicleInfo() : engLimitPtr(&maxCc),color(""),transmission(""),fuel(""),cc(0),body(""){
		}
		//parameterized vehicleInfo used to initialise data members to user-defined values as info in known
		vehicleInfo(string c, string t, string f, int s, string b) : engLimitPtr(&maxCc),color(c), transmission(t), fuel(f), cc(s), body(b){
		}
		//copy vehicleInfo needed because of const ptr member
		vehicleInfo(const vehicleInfo& o):engLimitPtr(&maxCc),color(o.color), transmission(o.transmission),fuel(o.fuel), cc(o.cc), body(o.body){
		}
		
		void display() const{
			cout<<"Color: "<<color<<endl;
			cout<<"Transmission: "<<transmission<<endl;
			cout<<"Fuel: "<<fuel<<endl;
			cout<<"CC: "<<cc<<endl;
			cout<<"Body: "<<body<<endl;
		}
		bool checkForAutomatic() const{ //const func 1 so that object isn't modified
			return transmission=="Automatic";
		}
		void updateInfo(string s, string t, string f, int c, string b){
			color=s;
			transmission=t;
			fuel=f;
			cc=c;
			body=b;
		}
		bool isEcoFriendly() const{ //const func 2
			return fuel=="Electric";
		}
		bool isWithinLimit() const{ //const func 3 so that cc remains within maxlimit
			return cc<=*engLimitPtr;
		}
		
};
const int vehicleInfo::maxCc;

//class 2
class repair{
	private:
		static const double thresh; //const data which is defined outisde class
		const double* threshPtr; //points to thresh
		static int repairCount; //shared count across all repair objects
		string repairType;
		string repairDate;
		double repairCost;
		string repairPlace;
		string description;
		
	public:
		//default repair used to initialise data members to default values when no repair needed
		repair():threshPtr(&thresh),repairType(""),repairDate(""),repairCost(0.0),repairPlace(""), description(""){
		}
		//parameterized repair used to initialise data members to user-defined values of known details
		repair(string t, string d, double c, string p, string e): threshPtr(&thresh),repairType(t),repairDate(d),repairCost(c),repairPlace(p),description(e){
			repairCount++;
		}
		//copy repair is used to initialise another repair object with the values of another repair object
		repair(const repair& o): threshPtr(&thresh){
			repairType=o.repairType;
			repairDate=o.repairDate;
			repairCost=o.repairCost;
			repairPlace=o.repairPlace;
			description=o.description;
		}
		static int getTotalRepairs(){
			return repairCount;
		}
		
		void display() const{
			cout<<"Repair Type: "<<repairType<<endl;
			cout<<"Repair Date: "<<repairDate<<endl;
			cout<<"Repair Cost: "<<repairCost<<endl;
			cout<<"Repair Shop: "<<repairPlace<<endl;
			cout<<"Repair Description: "<<description<<endl;
		}
		bool isExpensive() const{ //const func 3
			return repairCost>400000.0;
		}
		bool isWithinThresh() const{ //const func 4
			return repairCost<=*threshPtr;
		}
		void compareCost(double cost){
			if (repairCost>cost){
				cout<<"Repair "<<repairCost<<" is more expensive than "<<cost<<endl;
			}
			else if(repairCost<cost){
				cout<<"Repair "<<cost<<" is more expensive than "<<repairCost<<endl;
			}
			else{
				cout<<"Same repair cost!"<<endl;
			}
		}
		void updateCost(double c){
			repairCost=c;
			cout<<"Repair cost updated!"<<endl;
		}
		
};
const double repair::thresh=50000.0;
int repair::repairCount=0;

//class 3
class vehicle{
	private:
		static const int minYear=1980; //car older than 1980 cannot exist
		const int * minYearPtr; // const ptr pointing to minYear
		static int total; // static data vehicle count shared across program
		static double mostExp; // static data hightest price
		string brand;
		string model;
		double price;
		int year;
		double mileage;
		vehicleInfo inf; // composition 1 so they can only exist together
		repair history[3]; // composition 2 and array 1 so repair records are owned by vehicles
		int repairCount;
		
		
	public:
		//default vehicle to set default values into vehicle
		vehicle():minYearPtr(&minYear),brand(""),model(""),price(0.0),year(0),mileage(0.0),repairCount(0){
		}
		//parameterizaed vehicle (without vehicleInfo) to set user defined values into vehicle
		vehicle(string b, string m, double p, int y, double mil): minYearPtr(&minYear), brand(b), model(m), price(p), year(y), mileage(mil){
			total++;
			if (price>mostExp){
				mostExp=price;
			}
		}
		//overladed parameterized constructor used when all details including vehicleInfo is entered
		vehicle(string b, string m, double p, int y, double mil, vehicleInfo i): minYearPtr(&minYear), brand(b), model(m), price(p), year(y), mileage(mil), inf(i){
			total++;
			if (price>mostExp){
				mostExp=price;
			}
		}
		//copy vehicle to assign the values to another object of vehicle
		vehicle (const vehicle&v): minYearPtr(&minYear){
			inf=v.inf;
			brand=v.brand;
			model=v.model;
			price =v.price;
			year=v.year;
			mileage=v.mileage;
			repairCount=v.repairCount;
			int i;
			for (i=0; i<repairCount; i++){
				history[i]=v.history[i];
			}
		}
		//static functions because no object needed and to access static members only static func can be used
		static int getTotal(){
			return total;
		}
		static double getMostExp(){
			return mostExp;
		}
		//getters and setters used to access private data memebers when calling in other classes and main
		double getPrice() const{
			return price;
		}
		int getYear() const{
			return year;
		}
		double getMileage() const{
			return mileage;
		}
		void setPrice(double p){
			price=p;
			if (p>mostExp){
				mostExp=p;
			}
		}
		bool matchPrice(double l, double h) const{
			return price>=l&&price<=h;
		}
		bool matchBrand(string b) const{
			return brand==b;
		}
		bool matchModel(string m) const{
			return model==m;
		}
		void addRepair(const repair r){
			if (repairCount<3){
				history[repairCount++]=r;
			}
			else{
				cout<<"Repair history full!"<<endl;
			}
		}
		void display() const{
			cout<<"Brand: "<<brand<<endl;
			cout<<"Model: "<<model<<endl;
			cout<<"Year: "<<year<<endl;
			cout<<"Price: "<<price<<endl;
			cout<<"Mileage: "<<mileage<<endl;
			inf.display();
		}
		void displayRepairHistory() const{
			if(repairCount==0){
				cout<<"No record found"<<endl;
				return;
			}
			int i;
			for(i=0; i<repairCount;i++){
				history[i].display();
			}
		}
		bool isNew() const{
			return year>=2025;
		}
		bool isValid() const{
			return year>=*minYearPtr;
		}
};
const int vehicle::minYear;
int vehicle::total=0;
double vehicle::mostExp=0.0;

//class 4;
class message{
	private:
		static const int maxLength=100; //const max message length of 100 throughout program
		const int* msgLimitPtr; // points to max message length
		static int total; //counts all the messages
		string sender;
		string reciever;
		string content;
		string date;
		int messageID;
		
	public:
		//default message to create a blank message
		message(): msgLimitPtr(&maxLength), messageID(0), sender(""),reciever(""),content(""),date(""){
		}
		//parameterized message that buyer uses to send any message
		message(string s, string r, string c, string d):msgLimitPtr(&maxLength),messageID(++total),sender(s),reciever(r), content(c),date(d){
		}
		//copy message to duplicate the sent message
		message(const message& o):msgLimitPtr(&maxLength){
			messageID= o.messageID;
			sender=o.sender;
			reciever=o.reciever;
			content=o.content;
			date=o.date;
		}
		//static function as static members can only be accessed by them and no object needed 
		static int getTotalMsg(){
			return total;
		}
		void display() const{
			cout<<"Msg Num: "<<messageID<<endl;
			cout<<"From: "<<sender<<endl;
			cout<<"To: "<<reciever<<endl;
			cout<<"Date: "<<date<<endl;
			cout<<"Content: "<<content<<endl;
		}
		void send() const{
			cout<<"Message sent from "<<sender<<" to "<<reciever<<endl;
		}
		void reply(string r) const{
			cout<<"Reply by "<<sender<<" to "<<reciever<<" is "<<r<<endl;
		}
		bool lengthCheck()const{
			return (int)content.length()<=*msgLimitPtr;
		}
		
};
const int message::maxLength;
int message::total=0;

//class 5
class favourite{
	private:
		static const double minPrice;
		const double* minPricePtr; // const pointer points to minPrice
		int buyerID;
		int listingID;
		string vehicleName;
		string addedDate;
		double savedPrice;
		
	public:
		//initalise with default values
		favourite():minPricePtr(&minPrice), buyerID(0), listingID(0),vehicleName(""),addedDate(""),savedPrice(0.0){
		}
		//parameterized favourite used when buyer saves a listing
		favourite(int b, int l, string v, string d, double s): minPricePtr(&minPrice),buyerID(b),listingID(l),vehicleName(v),addedDate(d),savedPrice(s){
		}
		//copy favourite because of const ptr
		favourite(const favourite& o): minPricePtr(&minPrice){
			buyerID=o.buyerID;
			listingID=o.listingID;
			vehicleName=o.vehicleName;
			addedDate=o.addedDate;
			savedPrice=o.savedPrice;
		}
		//a getter is needed for main
		int getListID(){
			return listingID;
		}
		void displayfavDetails() const{
			cout<<"Vehicle Name: "<<vehicleName<<endl;
			cout<<"Listing Num: "<<listingID<<endl;
			cout<<"Saved Price: "<<savedPrice<<endl;
			cout<<"Added Date: "<<addedDate<<endl;
		}
		bool matchListing(int i){
			return listingID==i;
		}
		bool isPriceValid(){
			return savedPrice>=*minPricePtr;
		}
		bool isAffordable(double b) const{
			if (savedPrice<=b){
				cout<<vehicleName<<" is affordable!"<<endl;
				return true;
			}
			else{
				cout<<vehicleName<<" is overbudget!"<<endl;
				return false;
			}
		}
		
};
const double favourite::minPrice=10000;

//class 6
class listings{
	private:
		static const double maxPrice; //const data to have a constant max price limit
		const double* maxPricePtr; //const ptr points to maxPrice
		static int listingCount; //static data is a shared ID generator
		vehicle v;//composition 3
		string sellerName;
		string status;
		string postDate;
		bool isApproved;
		int listingID;
		
	public:
		//default listings to initialise empty list
		listings():maxPricePtr(&maxPrice), listingID(0),sellerName(""),status(""),isApproved(false){
		}
		//parameterized listings to be used when seller posts a listing
		listings(vehicle i, string seller, string d):maxPricePtr(&maxPrice){
			listingID=++listingCount;
			v=i;
			sellerName=seller;
			status="Pending";
			postDate=d;
			isApproved=false;
		}
		//copy listing when you need to safely copy things into other objects
		listings(const listings& o): maxPricePtr(&maxPrice){
			listingID=o.listingID;
			v=o.v;
			sellerName=o.sellerName;
			status=o.status;
			postDate=o.postDate;
			isApproved=o.isApproved;
		}
		static int getTotal(){
			return listingCount;
		}
		//2 getters needed externally
		int getListID() const{
			return listingID;
		}
		bool getIsApproved() const{
			return isApproved;
		}
		void display() const{
			cout<<"Listing ID: "<<listingID<<endl;
			cout<<"Status: "<<status<<endl;
			cout<<"Seller: "<<sellerName<<endl;
			cout<<"Posted: "<<postDate<<endl;
			v.display();
		}
		void approveListing(){
			status="Approved";
			isApproved=true;
		}
		void disapproveListing(){
			status="Disapproved";
			isApproved=false;
		}
		bool isPriceInLimit() const{
			return v.getPrice()<=*maxPricePtr;
		}
		bool match(string b, string m, double minP, double maxP, int minY, int maxY, double maxMil) const{
			return (b=="" || v.matchBrand(b))&&(m==""||v.matchModel(m))&&v.matchPrice(minP, maxP)&&v.getYear()>=minY&&v.getYear()<=maxY&&v.getMileage()<=maxMil;
		}
		void updateListing(double p){
			v.setPrice(p);
		}
};
int listings::listingCount=0;
const double listings::maxPrice=100000;

//class 7
class user{
	private:
		static const int min=4; //const data as a security rule
		const int* minPtr;//const pointer points min password
		static int userCount;// static data for counting total registered users
		static string lastLoggedIn; //static data most recent login name
		int userID;
		string name;
		string email;
		string password;
		string phone;
		string city;
		
	public:
		// default user to create guest placeholder
		user():minPtr(&min), userID(0), name(""),email(""),password(""),phone(""), city(""){
		}
		//parameterized user to register real seller or buyer
		user(string n, string e, string p, string ph, string c): minPtr(&min){
			userID=++userCount;
			name=n;
			email=e;
			password=p;
			phone=ph;
			city=c;
		}
		//copy user to duplicate user
		user(const user& o): minPtr(&min){
			minPtr=&min;
			userID=o.userID;
			name=o.name;
			email=o.email;
			password=o.password;
			phone=o.phone;
			city=o.city;
		}
		//static function to access static data members
		static int getTotal(){
			return userCount;
		}
		static string getLastLog(){
			return lastLoggedIn;
		}
		//getters used by other classes
		int getUserID() const{
			return userID;
		}
		string getName() const{
			return name;
		}
		void display() const{
			cout<<"Name: "<<name<<endl;
			cout<<"Email: "<<email<<endl;
			cout<<"Phone: "<<phone<<endl;
			cout<<"City: "<<city<<endl;
		}
		bool login(string e, string p){
			if(email==e&&password==p){
				cout<<"Login successful!"<<endl;
				lastLoggedIn=name;
				return true;
			}
			else{
				cout<<"Login failed. Please try again later."<<endl;
				return false;
			}
		}
		bool hasEmail(string e) const{
			return email==e;
		}
		bool isPasswordStrong() const{
			return (int)password.length()>=*minPtr;
		}
		void changePassword(string o, string n){
			if (password==o){
				password=n;
			}
			else {
				cout<<"Incorrect password!";
			}
		}
};
const int user::min;
int user::userCount=0;
string user::lastLoggedIn="None";

//class 8
class seller{
	private:
		user u; //composition 4
		listings l[10]; //aggregation 1
		int listCount;
		double total;
		string bank;
		
	public:
		//default to initialise some values
		seller(){
			listCount=0;
			total=0;
			bank="";
		}
		//parameterized seller used when a real seller appears on website
		seller(string n, string e, string p, string ph, string c, string b){
			u=user(n, e, p, ph, c);
			listCount=0;
			total=0;
			bank=b;
		}
		void addListings(const listings m){
			if (listCount<10){
				l[listCount++]=m;
				cout<<"List "<<m.getListID()<<" added to seller profile!"<<endl;
			}
			else{
				cout<<"Max 10 already reached!"<<endl;;
			}
		}
		void deleteList(int id){
			int i, j;
			for(i=0; i<listCount; i++){
				if (l[i].getListID()==id){
					for(j=i; j<listCount-1; j++){
						l[j]=l[j+1];
					}
					listCount--;
					return ;
				}
			}
			cout<<id<<" not found!"<<endl;
		}
		void displayListings() const{
			int i;
			for(i=0; i<listCount; i++){
				l[i].display();
			}
		}
		bool login(string e, string p){
			return u.login(e, p);
		}
		bool isPasswordStrong() const{
			return u.isPasswordStrong();
		}
		void displayUser() const{
			u.display();
		}
		void updateListing(int id, double p){
			int i;
			for(i=0; i<listCount; i++){
				if (l[i].getListID()==id){
					l[i].updateListing(p);
					return;
				}
			}
		}
		
};

//class 9
class buyer{
	private:
		user u; //composition 5
		favourite f[10]; //aggregtion 2
		int favCount;
		message m[10];
		int mCount;
		double budget;
		
	public:
		//default buyer to set intial values
		buyer(){
			favCount=0;
			mCount=0;
			budget=0;
		}
		//parameterized buyer to set user defined values
		buyer(string n, string e, string p,string ph, string c, double b): u(n,e, p, ph, c){
			favCount=0;
			mCount=0;
			budget=b;
		}
		//getters needed in main
		double getBudget() const{
			return budget;
		}
		int getFavCount() const{
			return favCount;
		}
		int getUserID() const{
			return u.getUserID();
		}
		void saveFavourite(const favourite fa){
			if (favCount<10){
				f[favCount++]=fa;
			}
			else{
				cout<<"Favourites list full!"<<endl;
			}
		}
		void removeFav(int listingID){
			int i;
			for(i=0; i<favCount; i++){
				if (f[i].matchListing(listingID)){
					int j;
					for(j=i; j<favCount-1; j++){
						f[j]=f[j+1];
					}
					favCount--;
					return;
				}
			}
			cout<<"Favourite not found!"<<endl;
		}
		void displayFav() const{
			int i;
			for(i=0; i<favCount; i++){
				f[i].displayfavDetails();
			}
		}
		void sendMessage(string r, string c, string d){
			if (mCount<10){
				message ms(u.getName(), r, c, d);
				m[mCount++]=ms;
				ms.send();
			}
			else{
				cout<<"Message outbox full!"<<endl;
			}
		}
		void displayMessages() const{
			if (mCount==0){
				cout<<"No messages"<<endl;
			}
			else{
				int i;
				for(i=0; i<mCount; i++){
					m[i].display();
				}
			}
		}
		bool login(string e, string p){
			return u.login(e, p);
		}
		bool isPasswordStrong() const{
			return u.isPasswordStrong();
		}
		void displayUser() const{
			u.display();
		}
		bool checkAffordability(double pr){
			return pr<budget;
		}

};

//class 10
class website{
	private:
		static int totalVisitors;//global visitor count
		const string webName;//const data so that website name is fixed
		const string date;//const data as launch date is fixed
		listings allListings[20];
		int listCount;
		string adminName;
		string adminEmail;
		string adminPassword;
		string accessLevel;
		static int totalAdmins; //static data counting number of admins
		
	public:
		//default site with built in values
		website(): webName("Trial"), date("12-02-2026"){
			listCount=0;
			adminName="";
			adminEmail="";
			adminPassword="";
			accessLevel="";
			totalAdmins++;
		}
		//parameterized site with all necessery info inserted by user
		website(string wn, string d, string an, string ae, string apass, string level): webName(wn), date(d){
			listCount=0;
			adminName=an;
			adminPassword=apass;
			accessLevel=level;
			totalAdmins++;
		}
		//static functions to access static data members
		static void incV(){
			totalVisitors++;
		}
		static int getTotal(){
			return totalVisitors;
		}
		static int getTotalAdmins(){
			return totalAdmins;
		}
		void addListings(const listings l){
			if (listCount<20){
				allListings[listCount++]=l;
				cout<<"List "<<l.getListID()<<" added to website!"<<endl;
			}
			else{
				cout<<"Max 10 already reached!"<<endl;;
			}
		}
		void deleteListings(int id){
			int i, j;
			for(i=0; i<listCount; i++){
				if (allListings[i].getListID()==id){
					for(j=i; j<listCount-1; j++){
						allListings[j]=allListings[j+1];
					}
					listCount--;
					return;
				}
			}
			cout<<id<<" not found!"<<endl;
		}
		void displayListings() const{
			int i;
			for(i=0; i<listCount; i++){
				allListings[i].display();
			}
		}
		int countApprovedListings() const{
			int count=0;
			int i;
			for (i=0; i<listCount; i++){
				if (allListings[i].getIsApproved()){
					count++;
				}
			}
			return count;
		}
		int countDisapprovedListings() const{
			int count=0;
			int i;
			for (i=0; i<listCount; i++){
				if (!allListings[i].getIsApproved()){
					count++;
				}
			}
			return count;
		}
		void adminApprove(int id){
			int i;
			for(i=0; i<listCount; i++){
				if(allListings[i].getListID()==id){
					allListings[i].approveListing();
				}
			}
		}
		void adminDisapprove(int id){
			int i;
			for(i=0; i<listCount; i++){
				if(allListings[i].getListID()==id){
					allListings[i].disapproveListing();
				}
			}
		}
		void searchListings(string b, string m, double min, double max, int minY, int maxY, double maxMil) const{
			bool found=false;
			int i;
			for(i=0; i<listCount; i++){
				if (allListings[i].getIsApproved()&&allListings[i].match(b, m, min, max, minY, maxY, maxMil)){
					allListings[i].display();
					found=true;
				}
			}
			if (!found){
				cout<<"No matching list found"<<endl;
			}
		}
		bool adminLogin(string e,string p){
			return adminEmail==e&&p==adminPassword;
		}
		
};
int website::totalVisitors=0;
int website::totalAdmins=0;

int main(){
	website s("Trial site", "1st March, 2026", "Admin", "admin@gmail.com", "admin0527", "Full");
	website::incV();
	website::incV();
	cout<<"Number of visitors: "<<website::getTotal()<<endl;
	s.adminLogin("admin@gmail.com", "admin0527");
	vehicleInfo ve1("Black", "Automatic", "Petrol", 670, "HatchBack");
	vehicleInfo ve2("White", "Manual", "Diesel", 1000, "Truck");
	vehicleInfo ve3("Silver", "Automatic", "Electric", 1500, "SUV");
	vehicle v1("Nissan", "Centra", 2300000.0, 2024,15000.0, ve1);
	vehicle v2("Toyota", "Corolla", 555000.0, 2020, 20000.0, ve2);
	vehicle v3("Jtour", "Tuscon", 950000.0, 2026, 1200.0);
	repair r1("Tyre rotation", "2025-03-02", 8000.0, "Local", "All 4");
	repair r2("Oil change", "2026-06-04",9000.0, "Suzuki workshop", "Full change");
	v2.addRepair(r2);
	v1.addRepair(r1);
	cout<<"Total repairs: "<<repair::getTotalRepairs()<<endl;
	seller s1("Eisha Tahir", "eisha@gmail.com", "eisha0527", "033534241","Karachi", "MCB");
	seller s2("Ashad Ali", "ashad@yahoo.com", "ashar3452", "031345452", "Islamabad","Habib");
	s1.login("eisha@gmail.com", "eisha0527");
	listings l1(v1, "Eisha Tahir", "2026-05-04");
	listings l2(v3, "Eisha Tahir", "2026-04-01");
	s1.addListings(l1);
	s1.addListings(l2);
	s.addListings(l1);
	s.addListings(l2);
	cout<<"Total listings: "<<listings::getTotal()<<endl;
	cout<<"Total vehicles: "<<vehicle::getTotal()<<endl;
	s.adminApprove(l1.getListID());
	s.adminApprove(l2.getListID());
	cout<<"Approved: "<<s.countApprovedListings()<<endl;
	cout<<"Disapproved: "<<s.countDisapprovedListings()<<endl;
	buyer b1("Aisha Rana", "aisha@gmail.com","aisha7685", "031654754", "Karachi", 300000.0);
	b1.login("aisha@gmail.com", "aisha7685");
	favourite f1(b1.getUserID(), l1.getListID(), "Nissan Centra", "2026-09-04", 250000.0);
	b1.saveFavourite(f1);
	b1.displayFav();
	b1.checkAffordability(40000);
	b1.removeFav(l1.getListID());
	cout<<"Favourites now: "<<b1.getFavCount()<<endl;
	b1.sendMessage("Eisha", "Is the nissan available?","2026-02-01");
	cout<<"Total messages: "<<message::getTotalMsg()<<endl;
	b1.displayMessages();
	s.searchListings("Nissan", "", 100000.0, 3000000.0, 2020, 2025,50000.0);
	s1.updateListing(l1.getListID(), 2000000);
	s.deleteListings(l2.getListID());
	v2.displayRepairHistory();
	cout<<"Total users: "<<user::getTotal()<<endl;
	return 0;

}
