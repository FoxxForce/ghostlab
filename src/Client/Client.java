import java.io.*;
import java.net.*;

public class Client{
    public static boolean VERB = false;
    public static void main(String[] args){
        try{
            if(args.length<2){
                System.out.println("2 arguments attendu : Adresse Hote et Port");
                return;
            }
            Socket sock = new Socket(args[0], Integer.valueOf(args[1]));
            BufferedReader br = new BufferedReader(new InputStreamReader(sock.getInputStream()));
            PrintWriter pw = new PrintWriter(new OutputStreamWriter(sock.getOutputStream()));
            Request rq = new Request(br, pw, sock.getOutputStream());
            rq.recvReplyGAME();
            while(rq.requestBeforeGame()){
            }
            rq.recvReplyPOSIT();
        } catch(Exception e){
            e.printStackTrace();
        }
    }
}