//
//  WQGitHub.h
//  WQ Files
//
//  My Repos: browse and change your GitHub repositories; each change is a commit.
//

#import <UIKit/UIKit.h>

// The My Repos screen, to push: sign in, repositories, folders, files.
UIViewController *_Nonnull wq_github_controller(void);
// A file shared to the app: shows what a patch, ZIP or file would change in a
// repository and offers to commit it. A ZIP can be an inspector instead.
void wq_github_open_shared(UIViewController *_Nullable from, NSURL *_Nonnull url, void (^_Nonnull inspector)(void));
// The last 10 builds across your repositories.
void wq_builds_show(UIViewController *_Nonnull from);
// A repository screen as a window saves it (nil for other screens), and back.
NSDictionary *_Nullable wq_github_entry(UIViewController *_Nonnull vc);
UIViewController *_Nonnull wq_github_screen(NSDictionary *_Nonnull entry);
// The terminal sheet opened from Home.
UIViewController *_Nonnull wq_terminal_controller(void);
