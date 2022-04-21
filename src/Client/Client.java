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
            Runnable run = ()->{
                try{
                    MulticastSocket mso=new MulticastSocket(rq.getPortMulticast());
                    mso.joinGroup(InetAddress.getByName(rq.getIpMulticast()));
                    byte[]data=new byte[250];
                    DatagramPacket paquet=new DatagramPacket(data,data.length);
                    while(true){
                        mso.receive(paquet);
                        String st=new String(paquet.getData(),0,paquet.getLength());
                        System.out.println("Message reçu en multicast :"+st);
                    }
                }catch(Exception e){
				    System.out.println(e);
                }
            };
            Thread t = new Thread(run);
			t.start();
            rq.recvReplyPOSIT();
            while(true){
                rq.requestDuringGame();
            }
        } catch(Exception e){
            e.printStackTrace();
        }
    }
}