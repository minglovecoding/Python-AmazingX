public class Main {
    public static void main(String[] args) {
        String a="A";
        String b="a";
        System.out.println(a.equals(b));
}
}
public Account(String requestedName){
    String name = requestedName;
    int a = 1;
    while(!isAvailable(name)){
        name = requestedName + a;
        a++;
    }
    username=name;
    }
    
public String getShortenedName() {
    String result = username;
    while (result.indexOf("-") >= 0){
        int j = result.indexOf("-");
        result = result.substring(0, j - 1) +
        result.substring(j + 1);
    }
    return result;
}